#include "Library.h"

#include <algorithm>

int Library::addPlaylist(const juce::String& name)
{
    playlists.push_back({ name, {} });
    return static_cast<int>(playlists.size()) - 1;
}

bool Library::addTrack(int playlistIndex, const Track& track)
{
    if (!juce::isPositiveAndBelow(playlistIndex, playlists.size()))
        return false;

    auto& paths = playlists[static_cast<size_t>(playlistIndex)].trackPaths;

    if (std::find(paths.begin(), paths.end(), track.path) != paths.end())
        return false;

    paths.push_back(track.path);
    tracks.insert({ track.path, track });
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
