#pragma once

#include <juce_core/juce_core.h>
#include <optional>
#include <random>
#include <vector>

enum class RepeatMode
{
    off,
    all,
    one
};

class PlayQueue
{
public:
    void setTracks(const std::vector<juce::String>& newTracks, const juce::String& currentTrack);
    void updateTracks(const std::vector<juce::String>& newTracks);

    void setShuffled(bool shouldBeShuffled);
    bool isShuffled() const { return shuffled; }

    void setRepeatMode(RepeatMode newMode) { repeatMode = newMode; }
    RepeatMode getRepeatMode() const { return repeatMode; }

    int size() const { return static_cast<int>(order.size()); }

    std::optional<juce::String> next();
    std::optional<juce::String> previous();
    std::optional<juce::String> afterTrackFinished();

private:
    juce::String getCurrent() const;
    void rebuildOrder(const juce::String& currentTrack);
    void startNewRound();

    std::vector<juce::String> tracks;
    std::vector<juce::String> order;
    int position = -1;

    bool shuffled = false;
    RepeatMode repeatMode = RepeatMode::off;
    std::mt19937 random{ std::random_device{}() };
};
