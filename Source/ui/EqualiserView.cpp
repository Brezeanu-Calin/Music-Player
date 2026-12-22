#include "EqualiserView.h"

EqualiserView::EqualiserView(PlayerEngine& engine)
    : graph(engine)
{
    addAndMakeVisible(graph);
    addAndMakeVisible(enabledButton);
    addAndMakeVisible(presetBox);

    enabledButton.onClick = [this] { readControls(); };

    presetBox.setTextWhenNothingSelected("Custom");
    presetBox.onChange = [this] { choosePreset(); };

    for (size_t i = 0; i < presets.size(); ++i)
        presetBox.addItem(presets[i].name, static_cast<int>(i) + 1);

    setupName(lowCutName, "Low cut");
    setupName(highCutName, "High cut");
    setupKnob(lowCutKnob, EqSettings::lowCutOff, 1000.0, 150.0, 0, " Hz");
    setupKnob(highCutKnob, 1000.0, EqSettings::highCutOff, 6000.0, 0, " Hz");

    for (size_t i = 0; i < bandControls.size(); ++i)
    {
        auto& band = bandControls[i];
        setupName(band.name, "Band " + juce::String(i + 1));
        setupKnob(band.frequency, 20.0, 20000.0, 640.0, 0, " Hz");
        setupKnob(band.gain, -EqSettings::maxGain, EqSettings::maxGain, 0.0, 1, " dB");
        setupKnob(band.q, 0.3, 8.0, 1.5, 1, " Q");
    }

    showSettings();
}

void EqualiserView::setupKnob(juce::Slider& knob, double minimum, double maximum, double middle, int decimals,
                              const juce::String& suffix)
{
    addAndMakeVisible(knob);
    knob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle(juce::Slider::TextBoxBelow, true, 70, 18);
    knob.setRange(minimum, maximum, decimals == 0 ? 1.0 : 0.1);
    knob.setSkewFactorFromMidPoint(middle);
    knob.setNumDecimalPlacesToDisplay(decimals);
    knob.setTextValueSuffix(suffix);
    knob.onValueChange = [this] { readControls(); };
}

void EqualiserView::setupName(juce::Label& label, const juce::String& text)
{
    addAndMakeVisible(label);
    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, juce::Colours::grey);
}

void EqualiserView::setSettings(const EqSettings& newSettings)
{
    settings = newSettings;
    showSettings();
    settingsWereChanged();
}

void EqualiserView::choosePreset()
{
    const auto index = presetBox.getSelectedItemIndex();

    if (index >= 0)
        setSettings(presets[static_cast<size_t>(index)].settings);
}

void EqualiserView::readControls()
{
    settings.enabled = enabledButton.getToggleState();
    settings.lowCut = static_cast<float>(lowCutKnob.getValue());
    settings.highCut = static_cast<float>(highCutKnob.getValue());

    for (size_t i = 0; i < bandControls.size(); ++i)
        settings.bands[i] = { static_cast<float>(bandControls[i].frequency.getValue()),
                              static_cast<float>(bandControls[i].gain.getValue()),
                              static_cast<float>(bandControls[i].q.getValue()) };

    settingsWereChanged();
}

void EqualiserView::showSettings()
{
    enabledButton.setToggleState(settings.enabled, juce::dontSendNotification);
    lowCutKnob.setValue(settings.lowCut, juce::dontSendNotification);
    highCutKnob.setValue(settings.highCut, juce::dontSendNotification);

    for (size_t i = 0; i < bandControls.size(); ++i)
    {
        bandControls[i].frequency.setValue(settings.bands[i].frequency, juce::dontSendNotification);
        bandControls[i].gain.setValue(settings.bands[i].gain, juce::dontSendNotification);
        bandControls[i].q.setValue(settings.bands[i].q, juce::dontSendNotification);
    }
}

void EqualiserView::settingsWereChanged()
{
    int presetId = 0;

    for (size_t i = 0; i < presets.size(); ++i)
        if (presets[i].settings.toString() == settings.toString())
            presetId = static_cast<int>(i) + 1;

    presetBox.setSelectedId(presetId, juce::dontSendNotification);
    graph.setSettings(settings);

    if (onSettingsChanged != nullptr)
        onSettingsChanged(settings);
}

void EqualiserView::resized()
{
    auto area = getLocalBounds().reduced(12, 6);

    auto header = area.removeFromTop(28);
    enabledButton.setBounds(header.removeFromLeft(120));
    presetBox.setBounds(header.removeFromLeft(180));

    area.removeFromTop(6);

    auto knobs = area.removeFromBottom(92);
    auto names = knobs.removeFromTop(20);
    const auto knobWidth = knobs.getWidth() / 14;

    lowCutName.setBounds(names.removeFromLeft(knobWidth));
    lowCutKnob.setBounds(knobs.removeFromLeft(knobWidth));

    for (auto& band : bandControls)
    {
        band.name.setBounds(names.removeFromLeft(knobWidth * 3));
        band.frequency.setBounds(knobs.removeFromLeft(knobWidth));
        band.gain.setBounds(knobs.removeFromLeft(knobWidth));
        band.q.setBounds(knobs.removeFromLeft(knobWidth));
    }

    highCutName.setBounds(names.removeFromLeft(knobWidth));
    highCutKnob.setBounds(knobs.removeFromLeft(knobWidth));

    area.removeFromBottom(6);
    graph.setBounds(area);
}
