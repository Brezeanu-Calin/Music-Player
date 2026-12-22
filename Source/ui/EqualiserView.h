#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "EqGraph.h"

class EqualiserView final : public juce::Component
{
public:
    explicit EqualiserView(PlayerEngine& engine);

    void resized() override;

    void setSettings(const EqSettings& newSettings);
    const EqSettings& getSettings() const { return settings; }

    std::function<void(const EqSettings&)> onSettingsChanged;

private:
    struct BandControls
    {
        juce::Label name;
        juce::Slider frequency;
        juce::Slider gain;
        juce::Slider q;
    };

    void setupKnob(juce::Slider& knob, double minimum, double maximum, double middle, int decimals,
                   const juce::String& suffix);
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
    juce::Slider lowCutKnob;
    std::array<BandControls, 4> bandControls;
    juce::Label highCutName;
    juce::Slider highCutKnob;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EqualiserView)
};
