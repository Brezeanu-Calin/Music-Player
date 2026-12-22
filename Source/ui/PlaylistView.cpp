#include "PlaylistView.h"
#include "FormatTime.h"
#include "Theme.h"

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

void PlaylistView::setPlayingPath(const juce::String& path)
{
    playingPath = path;
    list.repaint();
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

    const auto isPlaying = track->path == playingPath;
    const auto rowArea = juce::Rectangle<int>(width, height).toFloat().reduced(2.0f);

    if (selected)
    {
        g.setColour(Theme::accent.withAlpha(0.10f));
        g.fillRoundedRectangle(rowArea, 6.0f);
    }

    if (isPlaying)
    {
        g.setColour(Theme::active.withAlpha(0.12f));
        g.fillRoundedRectangle(rowArea, 6.0f);
        g.setColour(Theme::active);
        g.fillRoundedRectangle(rowArea.withWidth(3.0f), 1.5f);
    }

    auto area = juce::Rectangle<int>(width, height).reduced(12, 0);

    g.setFont(juce::FontOptions(16.0f));
    g.setColour(Theme::dimText);
    g.drawText(formatTime(track->lengthInSeconds), area.removeFromRight(60), juce::Justification::centredRight);
    g.drawText(juce::String(row + 1), area.removeFromLeft(36), juce::Justification::centredLeft);
    g.drawText(track->artist, area.removeFromRight(width / 3), juce::Justification::centredRight);

    if (!juce::File(track->path).existsAsFile())
        g.setColour(Theme::dimText.withAlpha(0.5f));
    else if (isPlaying)
        g.setColour(Theme::active);
    else
        g.setColour(Theme::text);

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

void PlaylistView::listBoxItemClicked(int row, const juce::MouseEvent& event)
{
    if (!event.mods.isPopupMenu())
        return;

    juce::PopupMenu menu;
    menu.addItem("Edit title and artist", [this, row] { onEditClicked(row); });
    menu.addItem("Move up", row > 0, false, [this, row] { onMoveClicked(row, row - 1); });
    menu.addItem("Move down", row < getNumRows() - 1, false, [this, row] { onMoveClicked(row, row + 1); });
    menu.addSeparator();
    menu.addItem("Remove from playlist", [this, row] { onRemoveClicked(row); });
    menu.showMenuAsync(juce::PopupMenu::Options());
}

bool PlaylistView::isInterestedInFileDrag(const juce::StringArray& paths)
{
    for (const auto& path : paths)
        if (path.endsWithIgnoreCase(".mp3"))
            return true;

    return false;
}

void PlaylistView::filesDropped(const juce::StringArray& paths, int, int)
{
    juce::Array<juce::File> files;

    for (const auto& path : paths)
        if (path.endsWithIgnoreCase(".mp3"))
            files.add(juce::File(path));

    if (onFilesDropped != nullptr)
        onFilesDropped(files);
}
