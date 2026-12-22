#pragma once

#include "EqFilters.h"
#include <atomic>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>

class Equaliser final : public juce::AudioSource
{
public:
    explicit Equaliser(juce::AudioSource& inputSource);

    void setSettings(const EqSettings& newSettings);

    void prepareToPlay(int samplesPerBlock, double newSampleRate) override;
    void releaseResources() override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& info) override;

private:
    struct AtomicBand
    {
        std::atomic<float> frequency{ 1000.0f };
        std::atomic<float> gain{ 0.0f };
        std::atomic<float> q{ 1.0f };
    };

    using Filter = juce::dsp::IIR::Filter<float>;

    EqSettings readSettings() const;
    void updateFilters();

    juce::AudioSource& input;

    std::atomic<bool> enabled{ true };
    std::atomic<float> lowCut{ EqSettings::lowCutOff };
    std::atomic<float> highCut{ EqSettings::highCutOff };
    std::array<AtomicBand, 4> bands;
    std::atomic<bool> settingsChanged{ true };

    double sampleRate = 44100.0;
    std::array<std::array<Filter, 8>, 2> channels;
    float outputGain = 1.0f;
    float previousOutputGain = 1.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Equaliser)
};
