#pragma once

#include <array>
#include <atomic>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <vector>

class SpectrumAnalyser final : public juce::AudioSource
{
public:
    static constexpr int numBars = 72;
    using Bars = std::array<float, numBars>;

    explicit SpectrumAnalyser(juce::AudioSource& inputSource);

    void prepareToPlay(int samplesPerBlock, double newSampleRate) override;
    void releaseResources() override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& info) override;

    const Bars& updateBars();

private:
    static constexpr int fftOrder = 12;
    static constexpr int fftSize = 1 << fftOrder;

    void readNewSamples();
    float getLevel(int firstBin, int lastBin) const;

    juce::AudioSource& input;
    std::atomic<double> sampleRate{ 44100.0 };

    juce::AbstractFifo fifo{ fftSize * 2 };
    std::vector<float> fifoSamples = std::vector<float>(fftSize * 2);

    juce::dsp::FFT fft{ fftOrder };
    juce::dsp::WindowingFunction<float> window{ fftSize, juce::dsp::WindowingFunction<float>::hann };
    std::vector<float> history = std::vector<float>(fftSize);
    std::vector<float> fftData = std::vector<float>(fftSize * 2);
    Bars bars{};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SpectrumAnalyser)
};
