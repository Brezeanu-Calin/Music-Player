#include "TransportBar.h"
#include "FormatTime.h"

TransportBar::TransportBar(PlayerEngine& playerEngine)
    : engine(playerEngine)
{
    addAndMakeVisible(playButton);
    addAndMakeVisible(positionSlider);
    addAndMakeVisible(volumeSlider);
    addAndMakeVisible(timeLabel);

    playButton.onClick = [this]
        {
            if (engine.isPlaying())
                engine.pause();
            else
                engine.play();
        };

    positionSlider.onDragEnd = [this] { engine.setPosition(positionSlider.getValue()); };

    volumeSlider.setRange(0.0, 1.0);
    volumeSlider.onValueChange = [this] { engine.setVolume(static_cast<float>(volumeSlider.getValue())); };
    volumeSlider.setValue(0.7);

    refresh();
    startTimerHz(30);
}

void TransportBar::refresh()
{
    const auto length = engine.getLength();

    playButton.setButtonText(engine.isPlaying() ? "Pause" : "Play");
    playButton.setEnabled(length > 0.0);
    positionSlider.setEnabled(length > 0.0);
    positionSlider.setRange(0.0, juce::jmax(length, 0.1));
}

void TransportBar::timerCallback()
{
    if (!positionSlider.isMouseButtonDown())
        positionSlider.setValue(engine.getPosition(), juce::dontSendNotification);

    timeLabel.setText(formatTime(positionSlider.getValue()) + " / " + formatTime(engine.getLength()),
        juce::dontSendNotification);
}

void TransportBar::resized()
{
    auto area = getLocalBounds().reduced(12);

    playButton.setBounds(area.removeFromLeft(80));
    volumeSlider.setBounds(area.removeFromRight(140));
    timeLabel.setBounds(area.removeFromRight(110));
    positionSlider.setBounds(area.reduced(12, 0));
}