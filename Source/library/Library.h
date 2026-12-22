#pragma once

#include <juce_core/juce_core.h>
#include <map>
#include <vector>

struct Track
{
    juce::String path;
    juce::String title;
    juce::String artist;
};

struct Playlist
{
    juce::String name;
    std::vector<juce::String> trackPaths;
};

class Library
{
public:
    int addPlaylist(const juce::String& name);
    bool addTrack(int playlistIndex, const Track& track);

    const std::vector<Playlist>& getPlaylists() const;
    const Track* findTrack(const juce::String& path) const;

private:
    std::vector<Playlist> playlists;
    std::map<juce::String, Track> tracks;
};
