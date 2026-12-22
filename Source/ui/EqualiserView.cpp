#include "EqualiserView.h"
#include "Theme.h"

EqualiserView::EqualiserView(PlayerEngine& engine)
    : graph(engine)
{
    addAndMakeVisible(graph);
    addAndMakeVisible(enabledButton);
    addAndMakeVisible(presetBox);

    graph.onSettingsChanged = [this](const EqSettings& newSettings) { setSettings(newSettings); };
    enabledButton.onClick = [this] { readControls(); };

    presetBox.setTextWhenNothingSelected("Custom");
    presetBox.onChange = [this] { choosePreset(); };

    for (size_t i = 0; i < presets.size(); ++i)
        presetBox.addItem(presets[i].name, static_cast<int>(i) + 1);

    setupName(lowCutName, "Low cut");
    setupName(highCutName, "High cut");
    setupName(lowCutKnobName, "Freq");
    setupName(highCutKnobName, "Freq");
    setupFrequencyKnob(lowCutKnob, EqSettings::lowCutOff, 1000.0, 150.0,
                       EqSettings::lowCutOff, EqSettings::lowCutOff);
    setupFrequencyKnob(highCutKnob, 1000.0, EqSettings::highCutOff, 6000.0,
                       EqSettings::highCutOff, EqSettings::highCutOff);
    lowCutKnob.setTooltip("Removes everything below this frequency");
    highCutKnob.setTooltip("Removes everything above this frequency");

    for (size_t i = 0; i < bandControls.size(); ++i)
    {
        auto& band = bandControls[i];
        const auto& defaults = settings.bands[i];

        setupName(band.name, "Band " + juce::String(i + 1));
        setupName(band.frequencyName, "Freq");
        setupName(band.gainName, "Gain");
        setupName(band.qName, "Q");

        setupFrequencyKnob(band.frequency, 20.0, 20000.0, 640.0, defaults.frequency, 0.0);
        setupKnob(band.gain, -EqSettings::maxGain, EqSettings::maxGain, 0.0, defaults.gain);
        setupKnob(band.q, 0.3, 8.0, 1.5, defaults.q);

        band.gain.setTextValueSuffix(" dB");
        band.frequency.setTooltip("Which sounds this band changes: low, middle or high");
        band.gain.setTooltip("How much louder or quieter they become");
        band.q.setTooltip("How narrow the band is: a higher Q touches fewer sounds");
    }

    for (auto* name : { &lowCutName, &highCutName, &bandControls[0].name, &bandControls[1].name,
                        &bandControls[2].name, &bandControls[3].name })
        name->setColour(juce::Label::textColourId, Theme::text);

    showSettings();
}

void EqualiserView::setupKnob(juce::Slider& knob, double minimum, double maximum, double middle,
                              double defaultValue)
{
    addAndMakeVisible(knob);
    knob.setSliderStyle(juce::Slider::Rotary);
    knob.setRepaintsOnMouseActivity(true);
    knob.setMouseCursor(juce::MouseCursor::PointingHandCursor);
    knob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 18);
    knob.setRange(minimum, maximum, 0.1);
    knob.setSkewFactorFromMidPoint(middle);
    knob.setDoubleClickReturnValue(true, defaultValue);
    knob.setNumDecimalPlacesToDisplay(1);
    knob.onValueChange = [this] { readControls(); };
}

void EqualiserView::setupFrequencyKnob(juce::Slider& knob, double minimum, double maximum, double middle,
                                       double defaultValue, double offValue)
{
    setupKnob(knob, minimum, maximum, middle, defaultValue);
    knob.setRange(minimum, maximum, 1.0);
    knob.setSkewFactorFromMidPoint(middle);

    knob.textFromValueFunction = [offValue](double value)
    {
        if (juce::approximatelyEqual(value, offValue))
            return juce::String("Off");

        if (value < 1000.0)
            return juce::String(juce::roundToInt(value)) + " Hz";

        return juce::String(value / 1000.0, 1) + " kHz";
    };

    knob.valueFromTextFunction = [offValue](const juce::String& text)
    {
        if (text.trim().equalsIgnoreCase("off"))
            return offValue;

        return text.getDoubleValue() * (text.containsIgnoreCase("k") ? 1000.0 : 1.0);
    };

    knob.updateText();
}

void EqualiserView::setupName(juce::Label& label, const juce::String& text)
{
    addAndMakeVisible(label);
    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, Theme::dimText);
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

void EqualiserView::paint(juce::Graphics& g)
{
    g.setColour(Theme::raised.withAlpha(0.55f));

    for (const auto& area : { lowCutArea, highCutArea, bandControls[0].area, bandControls[1].area,
                              bandControls[2].area, bandControls[3].area })
        g.fillRoundedRectangle(area.toFloat().reduced(3.0f, 0.0f), 8.0f);
}

static void placeKnob(juce::Rectangle<int> cell, juce::Label& name, juce::Slider& knob)
{
    name.setBounds(cell.removeFromTop(16));
    knob.setBounds(cell);
}

void EqualiserView::resized()
{
    auto area = getLocalBounds().reduced(12, 12);

    auto header = area.removeFromTop(28);
    enabledButton.setBounds(header.removeFromLeft(120));
    presetBox.setBounds(header.removeFromLeft(180));

    area.removeFromTop(6);

    auto controls = area.removeFromBottom(126);
    const auto knobWidth = controls.getWidth() / 14;

    lowCutArea = controls.removeFromLeft(knobWidth);
    highCutArea = controls.removeFromRight(knobWidth);

    auto cell = lowCutArea;
    lowCutName.setBounds(cell.removeFromTop(22));
    placeKnob(cell, lowCutKnobName, lowCutKnob);

    cell = highCutArea;
    highCutName.setBounds(cell.removeFromTop(22));
    placeKnob(cell, highCutKnobName, highCutKnob);

    const auto bandWidth = controls.getWidth() / static_cast<int>(bandControls.size());

    for (auto& band : bandControls)
    {
        band.area = controls.removeFromLeft(bandWidth);

        cell = band.area;
        band.name.setBounds(cell.removeFromTop(22));
        placeKnob(cell.removeFromLeft(bandWidth / 3), band.frequencyName, band.frequency);
        placeKnob(cell.removeFromLeft(bandWidth / 3), band.gainName, band.gain);
        placeKnob(cell, band.qName, band.q);
    }

    area.removeFromBottom(6);
    graph.setBounds(area);
}
