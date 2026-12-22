#include "MainComponent.h"
#include "Dialogs.h"

MainComponent::MainComponent()
{
    addAndMakeVisible(sidebar);
    addAndMakeVisible(playlistView);
    addAndMakeVisible(titleLabel);
    addAndMakeVisible(transportBar);

    titleLabel.setText("No file loaded", juce::dontSendNotification);
    titleLabel.setFont(juce::FontOptions(18.0f));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xff00e5ff));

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
    engine.onStateChanged = [this] { transportBar.refresh(); };

    if (library.getPlaylists().empty())
        library.addPlaylist("Playlist 1");

    sidebar.refresh();
    sidebar.select(0);

    setWantsKeyboardFocus(true);
    setSize(900, 600);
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
    playlistView.refresh();
}

void MainComponent::playTrack(int row)
{
    const auto* track = getTrack(row);

    if (track == nullptr)
        return;

    if (engine.loadFile(juce::File(track->path)))
    {
        titleLabel.setText(track->title, juce::dontSendNotification);
        engine.play();
    }
    else
    {
        engine.pause();
        titleLabel.setText("Failed to load " + track->title, juce::dontSendNotification);
    }

    transportBar.refresh();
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
    g.fillAll(juce::Colour(0xff0a0b12));
}

void MainComponent::resized()
{
    auto area = getLocalBounds();

    transportBar.setBounds(area.removeFromBottom(64));
    titleLabel.setBounds(area.removeFromBottom(32).reduced(12, 0));
    sidebar.setBounds(area.removeFromLeft(220));
    playlistView.setBounds(area);
}

const Track* MainComponent::getTrack(int row) const
{
    if (!juce::isPositiveAndBelow(currentPlaylist, library.getPlaylists().size()))
        return nullptr;

    const auto& paths = library.getPlaylists()[static_cast<size_t>(currentPlaylist)].trackPaths;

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
            playlistView.refresh();
        });
}

void MainComponent::removeTrack(int row)
{
    library.removeTrack(currentPlaylist, row);
    saveLibrary();
    playlistView.refresh();
}

void MainComponent::moveTrack(int fromRow, int toRow)
{
    library.moveTrack(currentPlaylist, fromRow, toRow);
    saveLibrary();
    playlistView.refresh();
}
