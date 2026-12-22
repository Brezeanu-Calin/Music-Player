#include "TransportBar.h"
#include "FormatTime.h"

TransportBar::TransportBar(PlayerEngine& playerEngine)
    : engine(playerEngine)
{
    for (auto* button : { &previousButton, &playButton, &nextButton,
                          &shuffleButton, &repeatAllButton, &repeatOneButton })
        addAndMakeVisible(button);

    for (auto* button : { &shuffleButton, &repeatAllButton, &repeatOneButton })
        button->setColour(juce::TextButton::textColourOnId, juce::Colour(0xff00e5ff));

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

    previousButton.onClick = [this] { onPreviousClicked(); };
    nextButton.onClick = [this] { onNextClicked(); };
    shuffleButton.onClick = [this] { onShuffleClicked(); };
    repeatAllButton.onClick = [this] { onRepeatAllClicked(); };
    repeatOneButton.onClick = [this] { onRepeatOneClicked(); };

    positionSlider.onDragEnd = [this] { engine.setPosition(positionSlider.getValue()); };

    volumeSlider.setRange(0.0, 1.0);
    volumeSlider.onValueChange = [this] { engine.setVolume(static_cast<float>(volumeSlider.getValue())); };

    showModes(false, RepeatMode::off);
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

void TransportBar::setVolume(double volume)
{
    volumeSlider.setValue(volume, juce::sendNotificationSync);
}

void TransportBar::showModes(bool shuffled, RepeatMode repeatMode)
{
    shuffleButton.setToggleState(shuffled, juce::dontSendNotification);
    repeatAllButton.setToggleState(repeatMode == RepeatMode::all, juce::dontSendNotification);
    repeatOneButton.setToggleState(repeatMode == RepeatMode::one, juce::dontSendNotification);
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

    previousButton.setBounds(area.removeFromLeft(56));
    area.removeFromLeft(6);
    playButton.setBounds(area.removeFromLeft(72));
    area.removeFromLeft(6);
    nextButton.setBounds(area.removeFromLeft(56));
    area.removeFromLeft(18);
    shuffleButton.setBounds(area.removeFromLeft(72));
    area.removeFromLeft(6);
    repeatAllButton.setBounds(area.removeFromLeft(110));
    area.removeFromLeft(6);
    repeatOneButton.setBounds(area.removeFromLeft(96));

    volumeSlider.setBounds(area.removeFromRight(130));
    timeLabel.setBounds(area.removeFromRight(100));
    positionSlider.setBounds(area.reduced(12, 0));
}
