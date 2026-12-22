#include "library/PlayQueue.h"
#include <set>

class PlayQueueTests final : public juce::UnitTest
{
public:
    PlayQueueTests() : juce::UnitTest("PlayQueue") {}

    void runTest() override
    {
        const std::vector<juce::String> tracks{ "a", "b", "c", "d" };

        beginTest("Repeat off stops after the last track");
        {
            PlayQueue queue;
            queue.setTracks(tracks, "c");

            expect(queue.next() == juce::String("d"));
            expect(!queue.next().has_value());
        }

        beginTest("Repeat all starts again from the first track");
        {
            PlayQueue queue;
            queue.setRepeatMode(RepeatMode::all);
            queue.setTracks(tracks, "d");

            expect(queue.next() == juce::String("a"));
        }

        beginTest("Repeat one repeats at the end, but Next still moves on");
        {
            PlayQueue queue;
            queue.setRepeatMode(RepeatMode::one);
            queue.setTracks(tracks, "b");

            expect(queue.afterTrackFinished() == juce::String("b"));
            expect(queue.next() == juce::String("c"));
        }

        beginTest("Previous goes back and stops at the first track");
        {
            PlayQueue queue;
            queue.setTracks(tracks, "b");

            expect(queue.previous() == juce::String("a"));
            expect(queue.previous() == juce::String("a"));
        }

        beginTest("Shuffle plays every track once before repeating");
        {
            PlayQueue queue;
            queue.setShuffled(true);
            queue.setRepeatMode(RepeatMode::all);
            queue.setTracks(tracks, "c");

            juce::String last = "c";

            for (int round = 0; round < 50; ++round)
            {
                std::set<juce::String> played;

                if (round == 0)
                    played.insert("c");

                while (played.size() < tracks.size())
                {
                    const auto track = *queue.next();
                    expect(track != last);
                    expect(played.insert(track).second);
                    last = track;
                }
            }
        }

        beginTest("Removing the current track continues with the one after it");
        {
            PlayQueue queue;
            queue.setTracks(tracks, "b");
            queue.updateTracks({ "a", "c", "d" });

            expect(queue.next() == juce::String("c"));
        }

        beginTest("An empty queue has nothing to play");
        {
            PlayQueue queue;
            queue.setRepeatMode(RepeatMode::all);
            queue.setTracks({}, {});

            expect(!queue.next().has_value());
            expect(!queue.previous().has_value());
            expect(!queue.afterTrackFinished().has_value());
        }
    }
};

static PlayQueueTests playQueueTests;
