#include "PlaylistSidebar.h"

PlaylistSidebar::PlaylistSidebar(const Library& libraryToShow)
    : library(libraryToShow)
{
    addAndMakeVisible(list);
    addAndMakeVisible(addButton);

    list.setModel(this);
    list.setRowHeight(36);

    addButton.onClick = [this]
    {
        if (onAddClicked != nullptr)
            onAddClicked();
    };
}

void PlaylistSidebar::refresh()
{
    list.updateContent();
    list.repaint();
}

void PlaylistSidebar::select(int playlistIndex)
{
    list.selectRow(playlistIndex);
}

int PlaylistSidebar::getNumRows()
{
    return static_cast<int>(library.getPlaylists().size());
}

void PlaylistSidebar::paintListBoxItem(int row, juce::Graphics& g, int width, int height, bool selected)
{
    if (!juce::isPositiveAndBelow(row, getNumRows()))
        return;

    if (selected)
        g.fillAll(juce::Colour(0xff16324a));

    g.setColour(selected ? juce::Colour(0xff00e5ff) : juce::Colours::lightgrey);
    g.setFont(juce::FontOptions(16.0f));
    g.drawText(library.getPlaylists()[static_cast<size_t>(row)].name,
               12, 0, width - 24, height, juce::Justification::centredLeft);
}

void PlaylistSidebar::selectedRowsChanged(int lastRowSelected)
{
    if (onPlaylistSelected != nullptr)
        onPlaylistSelected(lastRowSelected);
}

void PlaylistSidebar::resized()
{
    auto area = getLocalBounds().reduced(12);

    addButton.setBounds(area.removeFromBottom(36));
    area.removeFromBottom(12);
    list.setBounds(area);
}

void PlaylistSidebar::listBoxItemClicked(int row, const juce::MouseEvent& event)
{
    if (!event.mods.isPopupMenu())
        return;

    juce::PopupMenu menu;
    menu.addItem("Rename", [this, row] { onRenameClicked(row); });
    menu.addItem("Delete", [this, row] { onDeleteClicked(row); });
    menu.showMenuAsync(juce::PopupMenu::Options());
}
