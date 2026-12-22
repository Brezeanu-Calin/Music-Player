#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "library/Library.h"

class PlaylistSidebar final : public juce::Component,
                              private juce::ListBoxModel
{
public:
    explicit PlaylistSidebar(const Library& libraryToShow);

    void resized() override;
    void refresh();
    void select(int playlistIndex);

    std::function<void(int)> onPlaylistSelected;
    std::function<void()> onAddClicked;
    std::function<void(int)> onRenameClicked;
    std::function<void(int)> onDeleteClicked;

private:
    int getNumRows() override;
    void paintListBoxItem(int row, juce::Graphics& g, int width, int height, bool selected) override;
    void selectedRowsChanged(int lastRowSelected) override;
    void listBoxItemClicked(int row, const juce::MouseEvent& event) override;

    const Library& library;

    juce::ListBox list;
    juce::TextButton addButton { "+ Playlist" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlaylistSidebar)
};
