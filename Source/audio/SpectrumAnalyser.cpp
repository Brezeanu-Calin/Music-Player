#include "SpectrumAnalyser.h"

#include <algorithm>
#include <cmath>

SpectrumAnalyser::SpectrumAnalyser(juce::AudioSource& inputSource)
    : input(inputSource)
{
}

void SpectrumAnalyser::prepareToPlay(int samplesPerBlock, double newSampleRate)
{
    sampleRate = newSampleRate;
    input.prepareToPlay(samplesPerBlock, newSampleRate);
}

void SpectrumAnalyser::releaseResources()
{
    input.releaseResources();
}

void SpectrumAnalyser::getNextAudioBlock(const juce::AudioSourceChannelInfo& info)
{
    input.getNextAudioBlock(info);

    const auto numChannels = info.buffer->getNumChannels();

    if (numChannels == 0)
        return;

    int sample = info.startSample;
    const auto writer = fifo.write(juce::jmin(info.numSamples, fifo.getFreeSpace()));

    writer.forEach([&](int index)
    {
        float sum = 0.0f;

        for (int channel = 0; channel < numChannels; ++channel)
            sum += info.buffer->getSample(channel, sample);

        fifoSamples[static_cast<size_t>(index)] = sum / static_cast<float>(numChannels);
        ++sample;
    });
}

void SpectrumAnalyser::readNewSamples()
{
    const auto reader = fifo.read(juce::jmin(fftSize, fifo.getNumReady()));
    const auto numNew = reader.blockSize1 + reader.blockSize2;

    std::move(history.begin() + numNew, history.end(), history.begin());

    auto destination = history.end() - numNew;
    reader.forEach([&](int index) { *destination++ = fifoSamples[static_cast<size_t>(index)]; });
}

float SpectrumAnalyser::getLevel(int firstBin, int lastBin) const
{
    const auto highest = *std::max_element(fftData.begin() + firstBin, fftData.begin() + lastBin + 1);
    const auto decibels = juce::Decibels::gainToDecibels(highest * 2.0f / static_cast<float>(fftSize), -100.0f);

    return juce::jlimit(0.0f, 1.0f, juce::jmap(decibels, -70.0f, 0.0f, 0.0f, 1.0f));
}

const SpectrumAnalyser::Bars& SpectrumAnalyser::updateBars()
{
    readNewSamples();

    std::fill(fftData.begin(), fftData.end(), 0.0f);
    std::copy(history.begin(), history.end(), fftData.begin());
    window.multiplyWithWindowingTable(fftData.data(), static_cast<size_t>(fftSize));
    fft.performFrequencyOnlyForwardTransform(fftData.data());

    const auto getBin = [this](int bar)
    {
        const auto frequency = 20.0 * std::pow(1000.0, static_cast<double>(bar) / numBars);
        return juce::jlimit(1, fftSize / 2, static_cast<int>(frequency * fftSize / sampleRate));
    };

    for (int bar = 0; bar < numBars; ++bar)
    {
        const auto firstBin = getBin(bar);
        const auto lastBin = juce::jmax(firstBin, getBin(bar + 1) - 1);
        auto& level = bars[static_cast<size_t>(bar)];

        level = juce::jmax(getLevel(firstBin, lastBin), level - 0.03f);
    }

    return bars;
}
