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
    std::function<void(const EqSettings&)> onSettingsChanged;

    void mouseMove(const juce::MouseEvent& event) override;
    void mouseExit(const juce::MouseEvent& event) override;
    void mouseDrag(const juce::MouseEvent& event) override;
    void mouseDoubleClick(const juce::MouseEvent& event) override;
    void mouseWheelMove(const juce::MouseEvent& event, const juce::MouseWheelDetails& wheel) override;

private:
    void timerCallback() override;
    void updateCurve();

    float getX(double frequency) const;
    float getY(double decibels) const;
    juce::Point<float> getBandPoint(const EqBand& band) const;
    int findBand(juce::Point<float> position) const;
    void selectBand(int band);
    void drawBands(juce::Graphics& g) const;

    PlayerEngine& engine;
    EqSettings settings;
    SpectrumAnalyser::Bars bars{};
    juce::Path curve;
    int selectedBand = -1;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EqGraph)
};
