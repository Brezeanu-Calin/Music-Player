#include "MainComponent.h"

MainComponent::MainComponent()
{
	setSize(900, 600);
}

void MainComponent::paint(juce::Graphics& g)
{
	g.fillAll(juce::Colour(0xff0a0b12));
    
	g.setColour(juce::Colour(0xff00e5ff));
	g.setFont(juce::FontOptions(32.0f));
	g.drawText("Music Player", getLocalBounds(),
		juce::Justification::centred);
}

void MainComponent::resized()
{
	// This is called when the MainComponent is resized.
	// If you add any child components, this is where you should
	// update their positions.
}