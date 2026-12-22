#pragma once

#include <juce_core/juce_core.h>
#include <array>
#include <vector>

struct EqBand
{
    float frequency = 1000.0f;
    float gain = 0.0f;
    float q = 1.0f;
};

struct EqSettings
{
    static constexpr float lowCutOff = 20.0f;
    static constexpr float highCutOff = 20000.0f;
    static constexpr float maxGain = 12.0f;

    bool enabled = true;
    float lowCut = lowCutOff;
    float highCut = highCutOff;

    std::array<EqBand, 4> bands{ { { 80.0f, 0.0f, 1.0f },
                                   { 400.0f, 0.0f, 1.0f },
                                   { 2500.0f, 0.0f, 1.0f },
                                   { 10000.0f, 0.0f, 1.0f } } };

    juce::String toString() const;
    static EqSettings fromString(const juce::String& text);
};

struct EqPreset
{
    juce::String name;
    EqSettings settings;
};

std::vector<EqPreset> getEqPresets();
