#include "EqSettings.h"

juce::String EqSettings::toString() const
{
    juce::StringArray values;
    values.add(enabled ? "1" : "0");
    values.add(juce::String(lowCut));
    values.add(juce::String(highCut));

    for (const auto& band : bands)
    {
        values.add(juce::String(band.frequency));
        values.add(juce::String(band.gain));
        values.add(juce::String(band.q));
    }

    return values.joinIntoString(";");
}

EqSettings EqSettings::fromString(const juce::String& text)
{
    EqSettings settings;
    const auto values = juce::StringArray::fromTokens(text, ";", "");

    if (values.size() != 15)
        return settings;

    settings.enabled = values[0] == "1";
    settings.lowCut = juce::jlimit(lowCutOff, 1000.0f, values[1].getFloatValue());
    settings.highCut = juce::jlimit(1000.0f, highCutOff, values[2].getFloatValue());

    int index = 3;

    for (auto& band : settings.bands)
    {
        band.frequency = juce::jlimit(20.0f, 20000.0f, values[index++].getFloatValue());
        band.gain = juce::jlimit(-maxGain, maxGain, values[index++].getFloatValue());
        band.q = juce::jlimit(0.3f, 8.0f, values[index++].getFloatValue());
    }

    return settings;
}

static EqPreset makePreset(const juce::String& name, const std::array<float, 4>& gains)
{
    EqPreset preset;
    preset.name = name;

    for (size_t i = 0; i < gains.size(); ++i)
        preset.settings.bands[i].gain = gains[i];

    return preset;
}

std::vector<EqPreset> getEqPresets()
{
    return { makePreset("Flat", { 0.0f, 0.0f, 0.0f, 0.0f }),
             makePreset("Bass Boost", { 6.0f, 2.0f, 0.0f, 0.0f }),
             makePreset("Vocal", { -3.0f, 1.0f, 4.0f, 1.0f }),
             makePreset("Rock", { 4.0f, -2.0f, 2.0f, 4.0f }),
             makePreset("Treble Boost", { 0.0f, 0.0f, 2.0f, 6.0f }) };
}
