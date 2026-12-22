#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "library/Library.h"

class PlaylistView final : public juce::Component,
                           public juce::FileDragAndDropTarget,
                           private juce::ListBoxModel
{
public:
    explicit PlaylistView(const Library& libraryToShow);

    void resized() override;
    void refresh();
    void showPlaylist(int newPlaylistIndex);
    void setPlayingPath(const juce::String& path);

    std::function<void(int)> onTrackChosen;
    std::function<void()> onAddClicked;
    std::function<void(int)> onEditClicked;
    std::function<void(int)> onRemoveClicked;
    std::function<void(int, int)> onMoveClicked;
    std::function<void(const juce::Array<juce::File>&)> onFilesDropped;

    bool isInterestedInFileDrag(const juce::StringArray& paths) override;
    void filesDropped(const juce::StringArray& paths, int x, int y) override;

private:
    const Playlist* getPlaylist() const;

    int getNumRows() override;
    void paintListBoxItem(int row, juce::Graphics& g, int width, int height, bool selected) override;
    void listBoxItemClicked(int row, const juce::MouseEvent& event) override;
    void listBoxItemDoubleClicked(int row, const juce::MouseEvent& event) override;

    const Library& library;
    int playlistIndex = -1;
    juce::String playingPath;

    juce::Label nameLabel;
    juce::ListBox list;
    juce::TextButton addButton { "+ Add MP3" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlaylistView)
};
