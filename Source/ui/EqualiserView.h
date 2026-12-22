#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "EqGraph.h"

class EqualiserView final : public juce::Component
{
public:
    explicit EqualiserView(PlayerEngine& engine);

    void paint(juce::Graphics& g) override;
    void resized() override;

    void setSettings(const EqSettings& newSettings);
    const EqSettings& getSettings() const { return settings; }

    std::function<void(const EqSettings&)> onSettingsChanged;

private:
    struct BandControls
    {
        juce::Label name;
        juce::Label frequencyName;
        juce::Slider frequency;
        juce::Label gainName;
        juce::Slider gain;
        juce::Label qName;
        juce::Slider q;
        juce::Rectangle<int> area;
    };

    void setupKnob(juce::Slider& knob, double minimum, double maximum, double middle, double defaultValue);
    void setupFrequencyKnob(juce::Slider& knob, double minimum, double maximum, double middle,
                            double defaultValue, double offValue);
    void setupName(juce::Label& label, const juce::String& text);
    void choosePreset();
    void readControls();
    void showSettings();
    void settingsWereChanged();

    EqSettings settings;
    std::vector<EqPreset> presets{ getEqPresets() };

    EqGraph graph;
    juce::ComboBox presetBox;
    juce::ToggleButton enabledButton{ "Equaliser" };

    juce::Label lowCutName;
    juce::Label lowCutKnobName;
    juce::Slider lowCutKnob;
    std::array<BandControls, 4> bandControls;
    juce::Label highCutName;
    juce::Label highCutKnobName;
    juce::Slider highCutKnob;
    juce::Rectangle<int> lowCutArea;
    juce::Rectangle<int> highCutArea;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EqualiserView)
};
