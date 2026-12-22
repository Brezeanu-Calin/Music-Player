#include "Library.h"

#include <algorithm>

int Library::addPlaylist(const juce::String& name)
{
    playlists.push_back({ name, {} });
    return static_cast<int>(playlists.size()) - 1;
}

bool Library::addTrack(int playlistIndex, const Track& track)
{
    auto* playlist = findPlaylist(playlistIndex);

    if (playlist == nullptr)
        return false;

    auto& paths = playlist->trackPaths;

    if (std::find(paths.begin(), paths.end(), track.path) != paths.end())
        return false;

    paths.push_back(track.path);

    auto& savedTrack = tracks.insert({ track.path, track }).first->second;

    if (savedTrack.lengthInSeconds <= 0.0)
        savedTrack.lengthInSeconds = track.lengthInSeconds;

    return true;
}

const std::vector<Playlist>& Library::getPlaylists() const
{
    return playlists;
}

const Track* Library::findTrack(const juce::String& path) const
{
    const auto found = tracks.find(path);
    return found != tracks.end() ? &found->second : nullptr;
}

Playlist* Library::findPlaylist(int playlistIndex)
{
    if (!juce::isPositiveAndBelow(playlistIndex, playlists.size()))
        return nullptr;

    return &playlists[static_cast<size_t>(playlistIndex)];
}

void Library::renamePlaylist(int playlistIndex, const juce::String& newName)
{
    if (auto* playlist = findPlaylist(playlistIndex))
        if (newName.trim().isNotEmpty())
            playlist->name = newName.trim();
}

void Library::removePlaylist(int playlistIndex)
{
    if (findPlaylist(playlistIndex) != nullptr)
        playlists.erase(playlists.begin() + playlistIndex);
}

void Library::removeTrack(int playlistIndex, int row)
{
    if (auto* playlist = findPlaylist(playlistIndex))
        if (juce::isPositiveAndBelow(row, playlist->trackPaths.size()))
            playlist->trackPaths.erase(playlist->trackPaths.begin() + row);
}

void Library::moveTrack(int playlistIndex, int fromRow, int toRow)
{
    auto* playlist = findPlaylist(playlistIndex);

    if (playlist == nullptr)
        return;

    auto& paths = playlist->trackPaths;

    if (!juce::isPositiveAndBelow(fromRow, paths.size()) || !juce::isPositiveAndBelow(toRow, paths.size()))
        return;

    const auto path = paths[static_cast<size_t>(fromRow)];
    paths.erase(paths.begin() + fromRow);
    paths.insert(paths.begin() + toRow, path);
}

void Library::updateTrack(const juce::String& path, const juce::String& title, const juce::String& artist)
{
    const auto found = tracks.find(path);

    if (found == tracks.end())
        return;

    if (title.trim().isNotEmpty())
        found->second.title = title.trim();

    found->second.artist = artist.trim();
}
