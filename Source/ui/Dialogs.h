#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

struct TextField
{
    juce::String label;
    juce::String value;
};

void askForText(const juce::String& title,
                const std::vector<TextField>& fields,
                std::function<void(const juce::StringArray&)> onAccept);

void askForConfirmation(const juce::String& title,
                        const juce::String& message,
                        std::function<void()> onAccept);
