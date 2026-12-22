#include "EqGraph.h"

#include <cmath>

static constexpr double lowestFrequency = 20.0;
static constexpr double highestFrequency = 20000.0;
static constexpr double visibleDecibels = 15.0;

EqGraph::EqGraph(PlayerEngine& playerEngine)
    : engine(playerEngine)
{
    startTimerHz(30);
}

void EqGraph::setSettings(const EqSettings& newSettings)
{
    settings = newSettings;
    updateCurve();
}

void EqGraph::resized()
{
    updateCurve();
}

void EqGraph::timerCallback()
{
    bars = engine.updateSpectrum();
    repaint();
}

float EqGraph::getX(double frequency) const
{
    const auto position = std::log(frequency / lowestFrequency) / std::log(highestFrequency / lowestFrequency);
    return static_cast<float>(position * getWidth());
}

float EqGraph::getY(double decibels) const
{
    const auto limited = juce::jlimit(-visibleDecibels, visibleDecibels, decibels);
    return static_cast<float>(juce::jmap(limited, visibleDecibels, -visibleDecibels, 0.0, 1.0) * getHeight());
}

void EqGraph::updateCurve()
{
    constexpr double sampleRate = 48000.0;
    const auto stages = makeEqStages(settings, sampleRate);

    curve.clear();

    for (int x = 0; x <= getWidth(); x += 2)
    {
        const auto position = static_cast<double>(x) / juce::jmax(1, getWidth());
        const auto frequency = lowestFrequency * std::pow(highestFrequency / lowestFrequency, position);
        const auto y = getY(getEqGain(stages, frequency, sampleRate));

        if (x == 0)
            curve.startNewSubPath(0.0f, y);
        else
            curve.lineTo(static_cast<float>(x), y);
    }
}

void EqGraph::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff10121c));

    const auto barWidth = static_cast<float>(getWidth()) / SpectrumAnalyser::numBars;
    g.setColour(juce::Colour(0xffff2e88).withAlpha(0.45f));

    for (size_t i = 0; i < bars.size(); ++i)
    {
        const auto barHeight = bars[i] * static_cast<float>(getHeight());
        g.fillRect(static_cast<float>(i) * barWidth + 1.0f, static_cast<float>(getHeight()) - barHeight,
                   barWidth - 2.0f, barHeight);
    }

    g.setFont(juce::FontOptions(12.0f));

    for (const auto frequency : { 100, 1000, 10000 })
    {
        const auto x = static_cast<int>(getX(frequency));
        const auto text = frequency < 1000 ? juce::String(frequency) : juce::String(frequency / 1000) + "k";

        g.setColour(juce::Colours::white.withAlpha(0.12f));
        g.drawVerticalLine(x, 0.0f, static_cast<float>(getHeight()));
        g.setColour(juce::Colours::grey);
        g.drawText(text, x + 4, getHeight() - 18, 40, 16, juce::Justification::centredLeft);
    }

    g.setColour(juce::Colours::white.withAlpha(0.12f));
    g.drawHorizontalLine(static_cast<int>(getY(0.0)), 0.0f, static_cast<float>(getWidth()));

    g.setColour(juce::Colour(0xff00e5ff));
    g.strokePath(curve, juce::PathStrokeType(2.0f));
}
