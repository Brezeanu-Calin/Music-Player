#pragma once

#include "PlaylistSidebar.h"
#include "PlaylistView.h"
#include "TransportBar.h"
#include "audio/PlayerEngine.h"
#include "library/LibraryStore.h"
#include <juce_gui_basics/juce_gui_basics.h>

class MainComponent final : public juce::Component
{
public:
    MainComponent();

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
    void saveLibrary();

    LibraryStore store{ LibraryStore::getDefaultFile() };
    Library library{ store.load() };
    int currentPlaylist = -1;

    PlayerEngine engine;

    PlaylistSidebar sidebar{ library };
    PlaylistView playlistView{ library };
    TransportBar transportBar{ engine };
    juce::Label titleLabel;

    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
