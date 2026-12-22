#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "audio/PlayerEngine.h"

class EqGraph final : public juce::Component, private juce::Timer
{
public:
    explicit EqGraph(PlayerEngine& playerEngine);

    void paint(juce::Graphics& g) override;
    void resized() override;

    void setSettings(const EqSettings& newSettings);

private:
    void timerCallback() override;
    void updateCurve();

    float getX(double frequency) const;
    float getY(double decibels) const;

    PlayerEngine& engine;
    EqSettings settings;
    SpectrumAnalyser::Bars bars{};
    juce::Path curve;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EqGraph)
};
