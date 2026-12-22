#include "PlayQueue.h"

#include <algorithm>

void PlayQueue::setTracks(const std::vector<juce::String>& newTracks, const juce::String& currentTrack)
{
    tracks = newTracks;
    rebuildOrder(currentTrack);
}

void PlayQueue::updateTracks(const std::vector<juce::String>& newTracks)
{
    setTracks(newTracks, getCurrent());
}

void PlayQueue::setShuffled(bool shouldBeShuffled)
{
    if (shuffled == shouldBeShuffled)
        return;

    shuffled = shouldBeShuffled;
    rebuildOrder(getCurrent());
}

std::optional<juce::String> PlayQueue::next()
{
    if (order.empty())
        return std::nullopt;

    if (position + 1 < size())
        ++position;
    else if (repeatMode == RepeatMode::off)
        return std::nullopt;
    else
        startNewRound();

    return getCurrent();
}

std::optional<juce::String> PlayQueue::previous()
{
    if (order.empty())
        return std::nullopt;

    position = juce::jmax(0, position - 1);
    return getCurrent();
}

std::optional<juce::String> PlayQueue::afterTrackFinished()
{
    if (repeatMode == RepeatMode::one && position >= 0)
        return getCurrent();

    return next();
}

juce::String PlayQueue::getCurrent() const
{
    return position >= 0 ? order[static_cast<size_t>(position)] : juce::String();
}

void PlayQueue::rebuildOrder(const juce::String& currentTrack)
{
    order = tracks;

    if (shuffled)
        std::shuffle(order.begin(), order.end(), random);

    const auto found = std::find(order.begin(), order.end(), currentTrack);

    if (found == order.end())
    {
        position = juce::jlimit(-1, size() - 1, position - 1);
    }
    else if (shuffled)
    {
        std::iter_swap(order.begin(), found);
        position = 0;
    }
    else
    {
        position = static_cast<int>(std::distance(order.begin(), found));
    }
}

void PlayQueue::startNewRound()
{
    position = 0;

    if (!shuffled)
        return;

    const auto lastPlayed = order.back();
    std::shuffle(order.begin(), order.end(), random);

    if (order.front() == lastPlayed)
        std::swap(order.front(), order.back());
}
