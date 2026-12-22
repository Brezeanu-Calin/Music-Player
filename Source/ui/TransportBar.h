#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "audio/PlayerEngine.h"

class TransportBar final : public juce::Component, private juce::Timer
{
public:
	explicit TransportBar(PlayerEngine& engine);

	void resized() override;
	void refresh();

private:
	void timerCallback() override;

	PlayerEngine& engine;

	juce::TextButton playButton{ "Play" };
	juce::Slider positionSlider{ juce::Slider::LinearHorizontal, juce::Slider::NoTextBox };
	juce::Slider volumeSlider{ juce::Slider::LinearHorizontal, juce::Slider::NoTextBox };
	juce::Label timeLabel;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TransportBar)
};