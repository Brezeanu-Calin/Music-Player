#include "MainComponent.h"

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
                                            {} });

    saveLibrary();
    playlistView.refresh();
}

void MainComponent::playTrack(int row)
{
    const auto& playlist = library.getPlaylists()[static_cast<size_t>(currentPlaylist)];
    const auto* track = library.findTrack(playlist.trackPaths[static_cast<size_t>(row)]);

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
