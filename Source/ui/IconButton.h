#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

enum class Icon
{
    previous,
    play,
    pause,
    next,
    shuffle,
    repeat
};

class IconButton final : public juce::Button
{
public:
    IconButton(const juce::String& name, Icon iconToShow);

    void setIcon(Icon newIcon);
    void setBadge(const juce::String& newBadge);
    void setProminent(bool shouldBeProminent);

    void paintButton(juce::Graphics& g, bool highlighted, bool down) override;

private:
    Icon icon;
    juce::String badge;
    bool prominent = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(IconButton)
};
