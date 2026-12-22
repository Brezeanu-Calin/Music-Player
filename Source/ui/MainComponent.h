#pragma once

#include "EqualiserView.h"
#include "PlaylistSidebar.h"
#include "PlaylistView.h"
#include "TransportBar.h"
#include "audio/PlayerEngine.h"
#include "library/LibraryStore.h"
#include "library/PlayQueue.h"
#include <juce_gui_basics/juce_gui_basics.h>

class MainComponent final : public juce::Component
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;
    bool keyPressed(const juce::KeyPress& key) override;

private:
    void showPlaylist(int playlistIndex);
    void addPlaylist();
    void renamePlaylist(int index);
    void deletePlaylist(int index);
    void chooseFiles();
    void addFiles(const juce::Array<juce::File>& files);
    void playTrack(int row);
    void editTrack(int row);
    void removeTrack(int row);
    void moveTrack(int fromRow, int toRow);
    const Track* getTrack(int row) const;
    std::vector<juce::String> getTrackPaths(int playlistIndex) const;
    void saveLibrary();

    bool loadTrack(const juce::String& path);
    void playNext();
    void playPrevious();
    void playAfterFinish();
    void playFrom(std::optional<juce::String> path, std::function<std::optional<juce::String>()> getAnother);
    void toggleShuffle();
    void toggleRepeat(RepeatMode mode);
    void refreshQueue();
    void refreshTitle();

    void restoreSession();
    void saveSession();

    juce::PropertiesFile settings;
    LibraryStore store{ LibraryStore::getDefaultFile() };
    Library library{ store.load() };
    int currentPlaylist = -1;

    PlayQueue queue;
    int playingPlaylist = -1;
    juce::String playingPath;

    PlayerEngine engine;

    PlaylistSidebar sidebar{ library };
    PlaylistView playlistView{ library };
    EqualiserView equaliserView{ engine };
    TransportBar transportBar{ engine };
    juce::Label titleLabel;
    juce::TooltipWindow tooltips{ this };

    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
