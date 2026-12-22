#include "MainComponent.h"

MainComponent::MainComponent()
{
	addAndMakeVisible(openButton);
	addAndMakeVisible(titleLabel);

	titleLabel.setText("No file loaded", juce::dontSendNotification);

	titleLabel.setFont(juce::FontOptions(28.0f));
	titleLabel.setJustificationType(juce::Justification::centred);

	titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xff00e5ff));

	openButton.onClick = [this] {chooseFile(); };
	
	setSize(900, 600);
}

void MainComponent::chooseFile()
{
	fileChooser = std::make_unique<juce::FileChooser>(
		"Choose an MP3 file",
		juce::File::getSpecialLocation(juce::File::userMusicDirectory),
		"*.mp3");

	const auto chooserFlags = juce::FileBrowserComponent::openMode
		| juce::FileBrowserComponent::canSelectFiles;

	fileChooser->launchAsync(chooserFlags, [this](const juce::FileChooser& chooser)
		{
			const auto file = chooser.getResult();

			if (file.existsAsFile())
				openFile(file);
		});
}

void MainComponent::openFile(const juce::File& file)
{
	if (engine.loadFile(file))
	{
		titleLabel.setText(file.getFileName(), juce::dontSendNotification);
		engine.play();
	}
	else
	{
		titleLabel.setText("Failed to load file" + file.getFileName(), juce::dontSendNotification);
	}
}

void MainComponent::paint(juce::Graphics& g)
{
	g.fillAll(juce::Colour(0xff0a0b12));
    
	
}

void MainComponent::resized()
{
	auto area = getLocalBounds();

	openButton.setBounds(area.removeFromTop(60).reduced(12).removeFromLeft(120));
	titleLabel.setBounds(area);
}
