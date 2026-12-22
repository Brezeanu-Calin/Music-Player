#pragma once

#include "Equaliser.h"
#include "SpectrumAnalyser.h"
#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_audio_formats/juce_audio_formats.h>

class PlayerEngine final : private juce::ChangeListener
{
public:
    PlayerEngine();
    ~PlayerEngine() override;

    bool loadFile(const juce::File& file);
    double readLength(const juce::File& file);

    void play();
    void pause();
    bool isPlaying() const;

    void setPosition(double seconds);
    double getPosition() const;
    double getLength() const;

    void setVolume(float newVolume);
    float getVolume() const;
    void setEqSettings(const EqSettings& settings);
    const SpectrumAnalyser::Bars& updateSpectrum();

    std::function<void()> onStateChanged;
    std::function<void()> onTrackFinished;

private:
    void changeListenerCallback(juce::ChangeBroadcaster* source) override;

    juce::AudioDeviceManager deviceManager;
    juce::AudioFormatManager formatManager;
    juce::TimeSliceThread readAheadThread{ "Audio read-ahead" };

    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transport;
    Equaliser equaliser{ transport };
    SpectrumAnalyser analyser{ equaliser };
    juce::AudioSourcePlayer sourcePlayer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerEngine)
};