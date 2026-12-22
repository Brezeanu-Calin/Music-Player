#include "EqGraph.h"
#include "Theme.h"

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
    g.setColour(Theme::background);
    g.fillRoundedRectangle(getLocalBounds().toFloat(), 6.0f);

    const auto barWidth = static_cast<float>(getWidth()) / SpectrumAnalyser::numBars;
    g.setGradientFill(juce::ColourGradient::vertical(Theme::active, 0.0f, Theme::active.withAlpha(0.15f),
                                                     static_cast<float>(getHeight())));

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

        g.setColour(Theme::outline);
        g.drawVerticalLine(x, 0.0f, static_cast<float>(getHeight()));
        g.setColour(Theme::dimText);
        g.drawText(text, x + 4, getHeight() - 18, 40, 16, juce::Justification::centredLeft);
    }

    g.setColour(Theme::outline);
    g.drawHorizontalLine(static_cast<int>(getY(0.0)), 0.0f, static_cast<float>(getWidth()));

    Theme::drawGlowingLine(g, curve, settings.enabled ? Theme::accent : Theme::dimText, 2.0f);
    drawBands(g);
}

void EqGraph::drawBands(juce::Graphics& g) const
{
    for (size_t i = 0; i < settings.bands.size(); ++i)
    {
        const auto isSelected = static_cast<int>(i) == selectedBand;
        const auto size = isSelected ? 24.0f : 20.0f;
        const auto circle = juce::Rectangle<float>(size, size).withCentre(getBandPoint(settings.bands[i]));

        g.setColour(isSelected ? Theme::accent : Theme::raised);
        g.fillEllipse(circle);
        g.setColour(settings.enabled ? Theme::accent : Theme::dimText);
        g.drawEllipse(circle, 1.5f);

        g.setColour(isSelected ? Theme::background : Theme::text);
        g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
        g.drawText(juce::String(i + 1), circle, juce::Justification::centred);
    }
}

juce::Point<float> EqGraph::getBandPoint(const EqBand& band) const
{
    return { getX(band.frequency), getY(band.gain) };
}

int EqGraph::findBand(juce::Point<float> position) const
{
    int closestBand = -1;
    float closestDistance = 18.0f;

    for (size_t i = 0; i < settings.bands.size(); ++i)
    {
        const auto distance = position.getDistanceFrom(getBandPoint(settings.bands[i]));

        if (distance < closestDistance)
        {
            closestDistance = distance;
            closestBand = static_cast<int>(i);
        }
    }

    return closestBand;
}

void EqGraph::selectBand(int band)
{
    selectedBand = band;
    setMouseCursor(band >= 0 ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
}

void EqGraph::mouseMove(const juce::MouseEvent& event)
{
    selectBand(findBand(event.position));
}

void EqGraph::mouseExit(const juce::MouseEvent&)
{
    selectBand(-1);
}

void EqGraph::mouseDrag(const juce::MouseEvent& event)
{
    if (selectedBand < 0)
        return;

    const auto x = static_cast<double>(event.position.x) / juce::jmax(1, getWidth());
    const auto y = static_cast<double>(event.position.y) / juce::jmax(1, getHeight());
    const auto frequency = lowestFrequency * std::pow(highestFrequency / lowestFrequency, juce::jlimit(0.0, 1.0, x));
    const auto gain = juce::jmap(y, visibleDecibels, -visibleDecibels);

    auto& band = settings.bands[static_cast<size_t>(selectedBand)];
    band.frequency = static_cast<float>(std::round(frequency));
    band.gain = juce::jlimit(-EqSettings::maxGain, EqSettings::maxGain,
                             static_cast<float>(std::round(gain * 10.0) / 10.0));
    onSettingsChanged(settings);
}

void EqGraph::mouseDoubleClick(const juce::MouseEvent&)
{
    if (selectedBand < 0)
        return;

    settings.bands[static_cast<size_t>(selectedBand)].gain = 0.0f;
    onSettingsChanged(settings);
}

void EqGraph::mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails& wheel)
{
    if (selectedBand < 0)
        return;

    auto& q = settings.bands[static_cast<size_t>(selectedBand)].q;
    const auto step = wheel.deltaY > 0.0f ? 0.1f : -0.1f;
    q = juce::jlimit(0.3f, 8.0f, std::round((q + step) * 10.0f) / 10.0f);
    onSettingsChanged(settings);
}
