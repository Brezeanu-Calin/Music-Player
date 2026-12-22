#include "library/LibraryStore.h"
#include <iostream>

class LibraryTests final : public juce::UnitTest
{
public:
    LibraryTests() : juce::UnitTest("Library") {}

    void runTest() override
    {
        beginTest("The same track is added only once per playlist");
        {
            Library library;
            const auto index = library.addPlaylist("Rock");

            expect(library.addTrack(index, { "a.mp3", "Song A", "Artist", 180.0 }));
            expect(!library.addTrack(index, { "a.mp3", "Song A", "Artist", 180.0 }));
            expectEquals(static_cast<int>(library.getPlaylists()[0].trackPaths.size()), 1);
        }

        beginTest("Saving and loading keeps playlists and names");
        {
            const juce::TemporaryFile temp(".json");
            const LibraryStore store(temp.getFile());

            Library library;
            const auto index = library.addPlaylist("Rock");
            library.addTrack(index, { "a.mp3", "Song A", "Artist", 180.0 });

            expect(store.save(library));

            const auto loaded = store.load();
            expectEquals(static_cast<int>(loaded.getPlaylists().size()), 1);
            expectEquals(loaded.getPlaylists()[0].name, juce::String("Rock"));

            const auto* track = loaded.findTrack("a.mp3");
            expect(track != nullptr && track->title == "Song A");
        }

        beginTest("A broken file gives an empty library");
        {
            const juce::TemporaryFile temp(".json");
            temp.getFile().replaceWithText("this is not json");

            const LibraryStore store(temp.getFile());
            expect(store.load().getPlaylists().empty());
        }

        beginTest("Tracks can be moved and removed");
        {
            Library library;
            const auto index = library.addPlaylist("Rock");

            for (const auto* path : { "a.mp3", "b.mp3", "c.mp3" })
                library.addTrack(index, { path, path, {}, 180.0 });

            library.moveTrack(index, 0, 2);
            expect(library.getPlaylists()[0].trackPaths == std::vector<juce::String>{ "b.mp3", "c.mp3", "a.mp3" });

            library.removeTrack(index, 1);
            expect(library.getPlaylists()[0].trackPaths == std::vector<juce::String>{ "b.mp3", "a.mp3" });

            library.removeTrack(index, 99);
            expectEquals(static_cast<int>(library.getPlaylists()[0].trackPaths.size()), 2);
        }

        beginTest("Adding a track again fills in a missing length, but keeps the edited title");
        {
            Library library;
            const auto index = library.addPlaylist("Rock");
            library.addTrack(index, { "a.mp3", "Edited title", {}, 0.0 });
            library.removeTrack(index, 0);
            library.addTrack(index, { "a.mp3", "a", {}, 180.0 });

            expectEquals(library.findTrack("a.mp3")->lengthInSeconds, 180.0);
            expectEquals(library.findTrack("a.mp3")->title, juce::String("Edited title"));
        }

        beginTest("An edited title is visible in every playlist, and never empty");
        {
            Library library;
            library.addTrack(library.addPlaylist("Rock"), { "a.mp3", "Song A", {}, 180.0 });
            library.addTrack(library.addPlaylist("Gym"), { "a.mp3", "Song A", {}, 180.0 });

            library.updateTrack("a.mp3", "New title", "New artist");
            library.updateTrack("a.mp3", "   ", "New artist");

            expectEquals(library.findTrack("a.mp3")->title, juce::String("New title"));
            expectEquals(library.findTrack("a.mp3")->artist, juce::String("New artist"));
        }
    }
};

static LibraryTests libraryTests;

int main()
{
    juce::UnitTestRunner runner;
    runner.setAssertOnFailure(false);
    runner.runAllTests();

    int failures = 0;

    for (int i = 0; i < runner.getNumResults(); ++i)
        failures += runner.getResult(i)->failures;

    std::cout << (failures == 0 ? "All tests passed" : "Some tests failed") << std::endl;
    return failures == 0 ? 0 : 1;
}
