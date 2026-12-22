#include "PlaylistView.h"

PlaylistView::PlaylistView(const Library& libraryToShow)
    : library(libraryToShow)
{
    addAndMakeVisible(nameLabel);
    addAndMakeVisible(list);
    addAndMakeVisible(addButton);

    nameLabel.setFont(juce::FontOptions(24.0f));
    list.setModel(this);
    list.setRowHeight(44);

    addButton.onClick = [this]
    {
        if (onAddClicked != nullptr)
            onAddClicked();
    };
}

const Playlist* PlaylistView::getPlaylist() const
{
    const auto& playlists = library.getPlaylists();

    if (!juce::isPositiveAndBelow(playlistIndex, playlists.size()))
        return nullptr;

    return &playlists[static_cast<size_t>(playlistIndex)];
}

void PlaylistView::showPlaylist(int newPlaylistIndex)
{
    playlistIndex = newPlaylistIndex;
    list.deselectAllRows();
    refresh();
}

void PlaylistView::refresh()
{
    const auto* playlist = getPlaylist();

    nameLabel.setText(playlist != nullptr ? playlist->name : "No playlist selected",
                      juce::dontSendNotification);
    addButton.setEnabled(playlist != nullptr);

    list.updateContent();
    list.repaint();
}

int PlaylistView::getNumRows()
{
    const auto* playlist = getPlaylist();
    return playlist != nullptr ? static_cast<int>(playlist->trackPaths.size()) : 0;
}

void PlaylistView::paintListBoxItem(int row, juce::Graphics& g, int width, int height, bool selected)
{
    if (!juce::isPositiveAndBelow(row, getNumRows()))
        return;

    const auto* track = library.findTrack(getPlaylist()->trackPaths[static_cast<size_t>(row)]);

    if (track == nullptr)
        return;

    if (selected)
        g.fillAll(juce::Colour(0xff16324a));

    auto area = juce::Rectangle<int>(width, height).reduced(12, 0);

    g.setFont(juce::FontOptions(16.0f));
    g.setColour(juce::Colours::grey);
    g.drawText(juce::String(row + 1), area.removeFromLeft(36), juce::Justification::centredLeft);
    g.drawText(track->artist, area.removeFromRight(width / 3), juce::Justification::centredRight);

    g.setColour(juce::Colours::white);
    g.drawText(track->title, area, juce::Justification::centredLeft);
}

void PlaylistView::listBoxItemDoubleClicked(int row, const juce::MouseEvent&)
{
    if (onTrackChosen != nullptr)
        onTrackChosen(row);
}

void PlaylistView::resized()
{
    auto area = getLocalBounds().reduced(12);

    auto header = area.removeFromTop(36);
    addButton.setBounds(header.removeFromRight(120));
    nameLabel.setBounds(header);

    area.removeFromTop(12);
    list.setBounds(area);
}
