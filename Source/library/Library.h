#pragma once

#include <juce_core/juce_core.h>
#include <map>
#include <vector>

struct Track
{
    juce::String path;
    juce::String title;
    juce::String artist;
    double lengthInSeconds = 0.0;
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
    void renamePlaylist(int playlistIndex, const juce::String& newName);
    void removePlaylist(int playlistIndex);

    bool addTrack(int playlistIndex, const Track& track);
    void removeTrack(int playlistIndex, int row);
    void moveTrack(int playlistIndex, int fromRow, int toRow);
    void updateTrack(const juce::String& path, const juce::String& title, const juce::String& artist);

    const std::vector<Playlist>& getPlaylists() const;
    const Track* findTrack(const juce::String& path) const;

private:
    Playlist* findPlaylist(int playlistIndex);

    std::vector<Playlist> playlists;
    std::map<juce::String, Track> tracks;
};
