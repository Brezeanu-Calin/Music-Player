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

            expect(library.addTrack(index, { "a.mp3", "Song A", "Artist" }));
            expect(!library.addTrack(index, { "a.mp3", "Song A", "Artist" }));
            expectEquals(static_cast<int>(library.getPlaylists()[0].trackPaths.size()), 1);
        }

        beginTest("Saving and loading keeps playlists and names");
        {
            const juce::TemporaryFile temp(".json");
            const LibraryStore store(temp.getFile());

            Library library;
            const auto index = library.addPlaylist("Rock");
            library.addTrack(index, { "a.mp3", "Song A", "Artist" });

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
