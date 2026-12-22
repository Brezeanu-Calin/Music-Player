#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace Theme
{
    const juce::Colour background{ 0xff080a12 };
    const juce::Colour panel{ 0xff0f1320 };
    const juce::Colour raised{ 0xff1a2136 };
    const juce::Colour outline{ 0xff2c3654 };
    const juce::Colour text{ 0xffe6ecf8 };
    const juce::Colour dimText{ 0xff8592b5 };
    const juce::Colour accent{ 0xff00e5ff };
    const juce::Colour active{ 0xffff2e88 };

    inline void drawPanel(juce::Graphics& g, juce::Rectangle<int> bounds)
    {
        const auto area = bounds.toFloat().reduced(0.5f);

        g.setColour(panel);
        g.fillRoundedRectangle(area, 10.0f);
        g.setColour(outline.withAlpha(0.6f));
        g.drawRoundedRectangle(area, 10.0f, 1.0f);
    }

    inline void drawGlowingLine(juce::Graphics& g, const juce::Path& path, juce::Colour colour, float thickness)
    {
        for (const auto extraWidth : { 10.0f, 6.0f, 3.0f })
        {
            g.setColour(colour.withMultipliedAlpha(0.12f));
            g.strokePath(path, juce::PathStrokeType(thickness + extraWidth, juce::PathStrokeType::curved,
                                                    juce::PathStrokeType::rounded));
        }

        g.setColour(colour);
        g.strokePath(path, juce::PathStrokeType(thickness, juce::PathStrokeType::curved,
                                                juce::PathStrokeType::rounded));
    }
}
