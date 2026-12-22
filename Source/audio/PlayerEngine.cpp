#include "PlayerEngine.h"

PlayerEngine::PlayerEngine()
{
	formatManager.registerBasicFormats();
	readAheadThread.startThread();
	transport.addChangeListener(this);
	sourcePlayer.setSource(&analyser);

	deviceManager.initialiseWithDefaultDevices(0, 2);
	deviceManager.addAudioCallback(&sourcePlayer);

}

PlayerEngine::~PlayerEngine()
{
	deviceManager.removeAudioCallback(&sourcePlayer);
	sourcePlayer.setSource(nullptr);
	transport.setSource(nullptr);
	transport.removeChangeListener(this);
}

bool PlayerEngine::loadFile(const juce::File& file)
{
	std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));
	if (reader == nullptr)
		return false;
	const auto sampleRate = reader->sampleRate;
	auto newSource = std::make_unique<juce::AudioFormatReaderSource>(reader.release(), true);
	transport.setSource(newSource.get(), 32768, &readAheadThread, sampleRate);
	readerSource = std::move(newSource);

	return true;
}

void PlayerEngine::play()
{
	if (readerSource == nullptr)
		return;
	if (transport.getCurrentPosition() >= transport.getLengthInSeconds())
		transport.setPosition(0.0);
	
	transport.start();
}

void PlayerEngine::pause()
{
	transport.stop();
}

bool PlayerEngine::isPlaying() const
{
	return transport.isPlaying();
}

void PlayerEngine::setPosition(double seconds)
{
	transport.setPosition(seconds);
}

double PlayerEngine::getPosition() const
{
	return transport.getCurrentPosition();
}

double PlayerEngine::getLength() const
{
	return transport.getLengthInSeconds();
}

void PlayerEngine::setVolume(float newVolume)
{
	sourcePlayer.setGain(newVolume);
}

float PlayerEngine::getVolume() const
{
	return sourcePlayer.getGain();
}

void PlayerEngine::setEqSettings(const EqSettings& settings)
{
	equaliser.setSettings(settings);
}

const SpectrumAnalyser::Bars& PlayerEngine::updateSpectrum()
{
	return analyser.updateBars();
}

void PlayerEngine::changeListenerCallback(juce::ChangeBroadcaster*)
{
	const auto finished = readerSource != nullptr && transport.hasStreamFinished();

	if (onStateChanged != nullptr)
		onStateChanged();

	if (finished && onTrackFinished != nullptr)
		onTrackFinished();
}

double PlayerEngine::readLength(const juce::File& file)
{
    const std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));

    if (reader == nullptr || reader->sampleRate <= 0.0)
        return 0.0;

    return static_cast<double>(reader->lengthInSamples) / reader->sampleRate;
}
