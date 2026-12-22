#include "Equaliser.h"

Equaliser::Equaliser(juce::AudioSource& inputSource)
    : input(inputSource)
{
    setSettings({});
}

void Equaliser::setSettings(const EqSettings& newSettings)
{
    enabled = newSettings.enabled;
    lowCut = newSettings.lowCut;
    highCut = newSettings.highCut;

    for (size_t i = 0; i < bands.size(); ++i)
    {
        bands[i].frequency = newSettings.bands[i].frequency;
        bands[i].gain = newSettings.bands[i].gain;
        bands[i].q = newSettings.bands[i].q;
    }

    settingsChanged = true;
}

EqSettings Equaliser::readSettings() const
{
    EqSettings settings;
    settings.enabled = enabled;
    settings.lowCut = lowCut;
    settings.highCut = highCut;

    for (size_t i = 0; i < bands.size(); ++i)
        settings.bands[i] = { bands[i].frequency, bands[i].gain, bands[i].q };

    return settings;
}

void Equaliser::prepareToPlay(int samplesPerBlock, double newSampleRate)
{
    input.prepareToPlay(samplesPerBlock, newSampleRate);
    sampleRate = newSampleRate;

    updateFilters();
    previousOutputGain = outputGain;

    for (auto& filters : channels)
        for (auto& filter : filters)
            filter.reset();
}

void Equaliser::releaseResources()
{
    input.releaseResources();
}

void Equaliser::updateFilters()
{
    const auto settings = readSettings();
    const auto stages = makeEqStages(settings, sampleRate);

    for (auto& filters : channels)
        for (size_t i = 0; i < stages.size(); ++i)
            *filters[i].coefficients = stages[i];

    float highestGain = 0.0f;

    if (settings.enabled)
        for (const auto& band : settings.bands)
            highestGain = juce::jmax(highestGain, band.gain);

    outputGain = juce::Decibels::decibelsToGain(-highestGain);
}

void Equaliser::getNextAudioBlock(const juce::AudioSourceChannelInfo& info)
{
    input.getNextAudioBlock(info);

    if (settingsChanged.exchange(false))
        updateFilters();

    const auto numChannels = juce::jmin(info.buffer->getNumChannels(), static_cast<int>(channels.size()));

    for (int channel = 0; channel < numChannels; ++channel)
    {
        auto* samples = info.buffer->getWritePointer(channel, info.startSample);

        for (auto& filter : channels[static_cast<size_t>(channel)])
        {
            for (int i = 0; i < info.numSamples; ++i)
                samples[i] = filter.processSample(samples[i]);

            filter.snapToZero();
        }
    }

    info.buffer->applyGainRamp(info.startSample, info.numSamples, previousOutputGain, outputGain);
    previousOutputGain = outputGain;
}
