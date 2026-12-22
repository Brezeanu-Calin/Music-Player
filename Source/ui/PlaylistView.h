#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "library/Library.h"

class PlaylistView final : public juce::Component,
                           private juce::ListBoxModel
{
public:
    explicit PlaylistView(const Library& libraryToShow);

    void resized() override;
    void refresh();
    void showPlaylist(int newPlaylistIndex);

    std::function<void(int)> onTrackChosen;
    std::function<void()> onAddClicked;

private:
    const Playlist* getPlaylist() const;

    int getNumRows() override;
    void paintListBoxItem(int row, juce::Graphics& g, int width, int height, bool selected) override;
    void listBoxItemDoubleClicked(int row, const juce::MouseEvent& event) override;

    const Library& library;
    int playlistIndex = -1;

    juce::Label nameLabel;
    juce::ListBox list;
    juce::TextButton addButton { "+ Add MP3" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlaylistView)
};
