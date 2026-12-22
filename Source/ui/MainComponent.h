#pragma once

#include "audio/PlayerEngine.h"
#include "TransportBar.h"
#include <juce_gui_basics/juce_gui_basics.h>

class MainComponent final : public juce::Component
{
public:
    MainComponent();

    void paint(juce::Graphics& g) override;
    void resized() override;
	bool keyPressed(const juce::KeyPress& key) override;

private:
	void chooseFile();
	void openFile(const juce::File& file);

	PlayerEngine engine;
	TransportBar transportBar{ engine };

	juce::TextButton openButton{ "Open MP3" };
	juce::Label titleLabel;

	std::unique_ptr<juce::FileChooser> fileChooser;



    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};