#include "TransportBar.h"
#include "FormatTime.h"
#include "Theme.h"

TransportBar::TransportBar(PlayerEngine& playerEngine)
    : engine(playerEngine)
{
    playButton.setProminent(true);
    repeatOneButton.setBadge("1");

    for (auto* button : { &previousButton, &playButton, &nextButton,
                          &shuffleButton, &repeatAllButton, &repeatOneButton })
        addAndMakeVisible(button);

    addAndMakeVisible(positionSlider);
    addAndMakeVisible(volumeSlider);

    for (auto* label : { &positionLabel, &lengthLabel, &volumeLabel })
    {
        addAndMakeVisible(label);
        label->setColour(juce::Label::textColourId, Theme::dimText);
    }

    positionLabel.setJustificationType(juce::Justification::centredRight);
    volumeLabel.setJustificationType(juce::Justification::centredRight);
    volumeLabel.setText("Volume", juce::dontSendNotification);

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

    playButton.setIcon(engine.isPlaying() ? Icon::pause : Icon::play);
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

    positionLabel.setText(formatTime(positionSlider.getValue()), juce::dontSendNotification);
    lengthLabel.setText(formatTime(engine.getLength()), juce::dontSendNotification);
}

void TransportBar::resized()
{
    auto area = getLocalBounds().reduced(12, 4);

    auto timeRow = area.removeFromTop(24);
    positionLabel.setBounds(timeRow.removeFromLeft(56));
    lengthLabel.setBounds(timeRow.removeFromRight(56));
    positionSlider.setBounds(timeRow);

    auto buttons = area.withSizeKeepingCentre(360, area.getHeight());
    buttons.removeFromLeft(48);
    shuffleButton.setBounds(buttons.removeFromLeft(48));
    previousButton.setBounds(buttons.removeFromLeft(48));
    playButton.setBounds(buttons.removeFromLeft(72));
    nextButton.setBounds(buttons.removeFromLeft(48));
    repeatAllButton.setBounds(buttons.removeFromLeft(48));
    repeatOneButton.setBounds(buttons);

    volumeSlider.setBounds(area.removeFromRight(150));
    volumeLabel.setBounds(area.removeFromRight(70));
}
