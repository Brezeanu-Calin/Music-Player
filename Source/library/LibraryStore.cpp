#include "LibraryStore.h"

LibraryStore::LibraryStore(const juce::File& fileToUse)
    : file(fileToUse)
{
}

juce::File LibraryStore::getDefaultFile()
{
    return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
        .getChildFile("Music Player")
        .getChildFile("library.json");
}

bool LibraryStore::save(const Library& library) const
{
    juce::Array<juce::var> playlistList;

    for (const auto& playlist : library.getPlaylists())
    {
        juce::Array<juce::var> trackList;

        for (const auto& path : playlist.trackPaths)
        {
            const auto* track = library.findTrack(path);

            if (track == nullptr)
                continue;

            auto* trackObject = new juce::DynamicObject();
            trackObject->setProperty("path", track->path);
            trackObject->setProperty("title", track->title);
            trackObject->setProperty("artist", track->artist);
            trackObject->setProperty("length", track->lengthInSeconds);
            trackList.add(juce::var(trackObject));
        }

        auto* playlistObject = new juce::DynamicObject();
        playlistObject->setProperty("name", playlist.name);
        playlistObject->setProperty("tracks", trackList);
        playlistList.add(juce::var(playlistObject));
    }

    auto* root = new juce::DynamicObject();
    root->setProperty("playlists", playlistList);

    file.getParentDirectory().createDirectory();
    return file.replaceWithText(juce::JSON::toString(juce::var(root)));
}

Library LibraryStore::load() const
{
    Library library;

    if (!file.existsAsFile())
        return library;

    const auto json = juce::JSON::parse(file.loadFileAsString());
    const auto* playlistList = json["playlists"].getArray();

    if (playlistList == nullptr)
    {
        file.moveFileTo(file.getSiblingFile("library.backup.json"));
        return library;
    }

    for (const auto& playlistValue : *playlistList)
    {
        const auto index = library.addPlaylist(playlistValue["name"].toString());

        if (const auto* trackList = playlistValue["tracks"].getArray())
            for (const auto& trackValue : *trackList)
                library.addTrack(index, { trackValue["path"].toString(),
                                          trackValue["title"].toString(),
                                          trackValue["artist"].toString(),
                                          static_cast<double>(trackValue["length"]) });
    }

    return library;
}
