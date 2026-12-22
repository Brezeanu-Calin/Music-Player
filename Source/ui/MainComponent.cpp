#include "MainComponent.h"
#include "Dialogs.h"
#include "Theme.h"

#include <algorithm>

static juce::PropertiesFile::Options getSettingsOptions()
{
    juce::PropertiesFile::Options options;
    options.applicationName = "Music Player";
    options.folderName = "Music Player";
    options.filenameSuffix = ".settings";
    return options;
}

MainComponent::MainComponent()
    : settings(getSettingsOptions())
{
    addAndMakeVisible(sidebar);
    addAndMakeVisible(playlistView);
    addAndMakeVisible(equaliserView);
    addAndMakeVisible(transportBar);
    addAndMakeVisible(titleLabel);

    titleLabel.setText("No file loaded", juce::dontSendNotification);
    titleLabel.setFont(juce::FontOptions(18.0f));
    titleLabel.setColour(juce::Label::textColourId, Theme::accent);

    sidebar.onPlaylistSelected = [this](int index) { showPlaylist(index); };
    sidebar.onAddClicked = [this] { addPlaylist(); };
    playlistView.onAddClicked = [this] { chooseFiles(); };
    playlistView.onTrackChosen = [this](int row) { playTrack(row); };
    sidebar.onRenameClicked = [this](int index) { renamePlaylist(index); };
    sidebar.onDeleteClicked = [this](int index) { deletePlaylist(index); };
    playlistView.onEditClicked = [this](int row) { editTrack(row); };
    playlistView.onRemoveClicked = [this](int row) { removeTrack(row); };
    playlistView.onMoveClicked = [this](int fromRow, int toRow) { moveTrack(fromRow, toRow); };
    playlistView.onFilesDropped = [this](const juce::Array<juce::File>& files) { addFiles(files); };
    equaliserView.onSettingsChanged = [this](const EqSettings& eq) { engine.setEqSettings(eq); };
    transportBar.onPreviousClicked = [this] { playPrevious(); };
    transportBar.onNextClicked = [this] { playNext(); };
    transportBar.onShuffleClicked = [this] { toggleShuffle(); };
    transportBar.onRepeatAllClicked = [this] { toggleRepeat(RepeatMode::all); };
    transportBar.onRepeatOneClicked = [this] { toggleRepeat(RepeatMode::one); };
    engine.onStateChanged = [this] { transportBar.refresh(); };
    engine.onTrackFinished = [this] { playAfterFinish(); };

    if (library.getPlaylists().empty())
        library.addPlaylist("Playlist 1");

    sidebar.refresh();
    restoreSession();

    setWantsKeyboardFocus(true);
    setSize(1000, 760);
}

MainComponent::~MainComponent()
{
    saveSession();
}

void MainComponent::restoreSession()
{
    transportBar.setVolume(settings.getDoubleValue("volume", 0.7));
    equaliserView.setSettings(EqSettings::fromString(settings.getValue("equaliser")));

    queue.setShuffled(settings.getBoolValue("shuffle"));
    queue.setRepeatMode(static_cast<RepeatMode>(juce::jlimit(0, 2, settings.getIntValue("repeat"))));
    transportBar.showModes(queue.isShuffled(), queue.getRepeatMode());

    const auto lastPlaylist = static_cast<int>(library.getPlaylists().size()) - 1;
    sidebar.select(juce::jlimit(0, lastPlaylist, settings.getIntValue("playlist")));

    const auto path = settings.getValue("track");
    const auto paths = getTrackPaths(currentPlaylist);

    if (std::find(paths.begin(), paths.end(), path) != paths.end() && loadTrack(path))
    {
        playingPlaylist = currentPlaylist;
        queue.setTracks(paths, path);
    }
}

void MainComponent::saveSession()
{
    settings.setValue("volume", engine.getVolume());
    settings.setValue("equaliser", equaliserView.getSettings().toString());
    settings.setValue("shuffle", queue.isShuffled());
    settings.setValue("repeat", static_cast<int>(queue.getRepeatMode()));
    settings.setValue("playlist", playingPlaylist >= 0 ? playingPlaylist : currentPlaylist);
    settings.setValue("track", playingPath);
    settings.saveIfNeeded();
}

void MainComponent::showPlaylist(int playlistIndex)
{
    currentPlaylist = playlistIndex;
    playlistView.showPlaylist(playlistIndex);
}

void MainComponent::addPlaylist()
{
    const auto number = static_cast<int>(library.getPlaylists().size()) + 1;
    const auto index = library.addPlaylist("Playlist " + juce::String(number));

    saveLibrary();
    sidebar.refresh();
    sidebar.select(index);
}

void MainComponent::chooseFiles()
{
    fileChooser = std::make_unique<juce::FileChooser>(
        "Choose MP3 files",
        juce::File::getSpecialLocation(juce::File::userMusicDirectory),
        "*.mp3");

    const auto chooserFlags = juce::FileBrowserComponent::openMode
        | juce::FileBrowserComponent::canSelectFiles
        | juce::FileBrowserComponent::canSelectMultipleItems;

    fileChooser->launchAsync(chooserFlags, [this](const juce::FileChooser& chooser)
        {
            addFiles(chooser.getResults());
        });
}

void MainComponent::addFiles(const juce::Array<juce::File>& files)
{
    for (const auto& file : files)
        library.addTrack(currentPlaylist, { file.getFullPathName(),
                                            file.getFileNameWithoutExtension(),
                                            {},
                                            engine.readLength(file) });

    saveLibrary();
    refreshQueue();
    playlistView.refresh();
}

void MainComponent::playTrack(int row)
{
    const auto* track = getTrack(row);

    if (track == nullptr)
        return;

    playingPlaylist = currentPlaylist;
    queue.setTracks(getTrackPaths(currentPlaylist), track->path);

    if (loadTrack(track->path))
    {
        engine.play();
    }
    else
    {
        engine.pause();
        titleLabel.setText("Failed to load " + track->title, juce::dontSendNotification);
    }
}

bool MainComponent::loadTrack(const juce::String& path)
{
    if (!engine.loadFile(juce::File(path)))
        return false;

    playingPath = path;
    playlistView.setPlayingPath(path);
    refreshTitle();
    transportBar.refresh();
    return true;
}

void MainComponent::playNext()
{
    playFrom(queue.next(), [this] { return queue.next(); });
}

void MainComponent::playPrevious()
{
    if (engine.getPosition() > 3.0)
        engine.setPosition(0.0);
    else
        playFrom(queue.previous(), [this] { return queue.previous(); });
}

void MainComponent::playAfterFinish()
{
    playFrom(queue.afterTrackFinished(), [this] { return queue.next(); });
}

void MainComponent::playFrom(std::optional<juce::String> path,
                             std::function<std::optional<juce::String>()> getAnother)
{
    for (int attempt = 0; attempt < queue.size() && path.has_value(); ++attempt)
    {
        if (loadTrack(*path))
        {
            engine.play();
            return;
        }

        path = getAnother();
    }
}

void MainComponent::toggleShuffle()
{
    queue.setShuffled(!queue.isShuffled());
    transportBar.showModes(queue.isShuffled(), queue.getRepeatMode());
}

void MainComponent::toggleRepeat(RepeatMode mode)
{
    queue.setRepeatMode(queue.getRepeatMode() == mode ? RepeatMode::off : mode);
    transportBar.showModes(queue.isShuffled(), queue.getRepeatMode());
}

void MainComponent::refreshQueue()
{
    if (currentPlaylist == playingPlaylist)
        queue.updateTracks(getTrackPaths(playingPlaylist));
}

void MainComponent::refreshTitle()
{
    const auto* track = library.findTrack(playingPath);

    if (track == nullptr)
        return;

    const auto artist = track->artist.isNotEmpty() ? track->artist + " - " : juce::String();
    titleLabel.setText(artist + track->title, juce::dontSendNotification);
}

void MainComponent::saveLibrary()
{
    if (!store.save(library))
        titleLabel.setText("Could not save the library", juce::dontSendNotification);
}

bool MainComponent::keyPressed(const juce::KeyPress& key)
{
    if (key == juce::KeyPress(' ')) // Spacebar
    {
        if (engine.isPlaying())
            engine.pause();
        else
            engine.play();
        return true;
    }
    return false;
}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(Theme::background);

    Theme::drawPanel(g, sidebar.getBounds().reduced(4));
    Theme::drawPanel(g, playlistView.getBounds().reduced(4));
    Theme::drawPanel(g, equaliserView.getBounds().reduced(4));
}

void MainComponent::resized()
{
    auto area = getLocalBounds();

    const auto transportArea = area.removeFromBottom(92);
    transportBar.setBounds(transportArea);
    titleLabel.setBounds(transportArea.withTrimmedTop(28).withWidth(getWidth() / 2 - 144).reduced(12, 0));
    equaliserView.setBounds(area.removeFromBottom(328));
    sidebar.setBounds(area.removeFromLeft(220));
    playlistView.setBounds(area);
}

std::vector<juce::String> MainComponent::getTrackPaths(int playlistIndex) const
{
    if (!juce::isPositiveAndBelow(playlistIndex, library.getPlaylists().size()))
        return {};

    return library.getPlaylists()[static_cast<size_t>(playlistIndex)].trackPaths;
}

const Track* MainComponent::getTrack(int row) const
{
    const auto paths = getTrackPaths(currentPlaylist);

    if (!juce::isPositiveAndBelow(row, paths.size()))
        return nullptr;

    return library.findTrack(paths[static_cast<size_t>(row)]);
}

void MainComponent::renamePlaylist(int index)
{
    const auto name = library.getPlaylists()[static_cast<size_t>(index)].name;

    askForText("Rename playlist", { { "Name", name } }, [this, index](const juce::StringArray& values)
        {
            library.renamePlaylist(index, values[0]);
            saveLibrary();
            sidebar.refresh();
            playlistView.refresh();
        });
}

void MainComponent::deletePlaylist(int index)
{
    const auto name = library.getPlaylists()[static_cast<size_t>(index)].name;

    askForConfirmation("Delete playlist", "Delete \"" + name + "\"? Your MP3 files stay on disk.", [this, index]
        {
            library.removePlaylist(index);

            if (playingPlaylist == index)
                playingPlaylist = -1;
            else if (playingPlaylist > index)
                --playingPlaylist;

            if (library.getPlaylists().empty())
                library.addPlaylist("Playlist 1");

            saveLibrary();
            sidebar.refresh();
            sidebar.select(0);
            showPlaylist(0);
        });
}

void MainComponent::editTrack(int row)
{
    const auto* track = getTrack(row);

    if (track == nullptr)
        return;

    const auto path = track->path;

    askForText("Edit track", { { "Title", track->title }, { "Artist", track->artist } },
        [this, path](const juce::StringArray& values)
        {
            library.updateTrack(path, values[0], values[1]);
            saveLibrary();
            refreshTitle();
            playlistView.refresh();
        });
}

void MainComponent::removeTrack(int row)
{
    library.removeTrack(currentPlaylist, row);
    saveLibrary();
    refreshQueue();
    playlistView.refresh();
}

void MainComponent::moveTrack(int fromRow, int toRow)
{
    library.moveTrack(currentPlaylist, fromRow, toRow);
    saveLibrary();
    refreshQueue();
    playlistView.refresh();
}
