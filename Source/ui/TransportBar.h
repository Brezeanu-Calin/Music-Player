#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "audio/PlayerEngine.h"
#include "library/PlayQueue.h"

class TransportBar final : public juce::Component, private juce::Timer
{
public:
    explicit TransportBar(PlayerEngine& engine);

    void resized() override;
    void refresh();
    void setVolume(double volume);
    void showModes(bool shuffled, RepeatMode repeatMode);

    std::function<void()> onPreviousClicked;
    std::function<void()> onNextClicked;
    std::function<void()> onShuffleClicked;
    std::function<void()> onRepeatAllClicked;
    std::function<void()> onRepeatOneClicked;

private:
    void timerCallback() override;

    PlayerEngine& engine;

    juce::TextButton previousButton{ "Prev" };
    juce::TextButton playButton{ "Play" };
    juce::TextButton nextButton{ "Next" };
    juce::TextButton shuffleButton{ "Shuffle" };
    juce::TextButton repeatAllButton{ "Repeat playlist" };
    juce::TextButton repeatOneButton{ "Repeat song" };

    juce::Slider positionSlider{ juce::Slider::LinearHorizontal, juce::Slider::NoTextBox };
    juce::Slider volumeSlider{ juce::Slider::LinearHorizontal, juce::Slider::NoTextBox };
    juce::Label timeLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TransportBar)
};
