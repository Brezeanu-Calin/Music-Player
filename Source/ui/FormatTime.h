#pragma once

#include <juce_core/juce_core.h>

inline juce::String formatTime(double seconds)
{
    const auto total = static_cast<int>(seconds);
    return juce::String(total / 60) + ":" + juce::String(total % 60).paddedLeft('0', 2);
}
