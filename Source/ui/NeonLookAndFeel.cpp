#include "NeonLookAndFeel.h"
#include "Theme.h"

NeonLookAndFeel::NeonLookAndFeel()
    : LookAndFeel_V4(ColourScheme(Theme::background, Theme::raised, Theme::panel,
                                  Theme::outline, Theme::text, Theme::accent.withAlpha(0.18f),
                                  Theme::text, Theme::accent.withAlpha(0.25f), Theme::text))
{
    setDefaultSansSerifTypefaceName("Segoe UI");

    setColour(juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour(juce::Slider::textBoxTextColourId, Theme::text);
    setColour(juce::TextButton::textColourOnId, Theme::accent);
    setColour(juce::ScrollBar::thumbColourId, Theme::outline);
    setColour(juce::AlertWindow::backgroundColourId, Theme::panel);
    setColour(juce::TextEditor::focusedOutlineColourId, Theme::accent);
}

void NeonLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button, const juce::Colour&,
                                           bool highlighted, bool down)
{
    const auto area = button.getLocalBounds().toFloat().reduced(1.0f);
    const auto edge = highlighted || button.getToggleState() ? Theme::accent : Theme::outline;

    g.setColour(down ? Theme::outline : Theme::raised);
    g.fillRoundedRectangle(area, 8.0f);
    g.setColour(button.isEnabled() ? edge : edge.withAlpha(0.4f));
    g.drawRoundedRectangle(area, 8.0f, 1.0f);
}

void NeonLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button, bool highlighted, bool)
{
    const auto isOn = button.getToggleState();
    auto area = button.getLocalBounds().toFloat();
    const auto track = area.removeFromLeft(34.0f).withSizeKeepingCentre(34.0f, 18.0f);
    const auto knobX = isOn ? track.getRight() - 16.0f : track.getX() + 2.0f;

    g.setColour(isOn ? Theme::accent.withAlpha(0.3f) : Theme::raised);
    g.fillRoundedRectangle(track, 9.0f);
    g.setColour(isOn || highlighted ? Theme::accent : Theme::outline);
    g.drawRoundedRectangle(track.reduced(0.5f), 9.0f, 1.0f);
    g.fillEllipse(knobX, track.getY() + 2.0f, 14.0f, 14.0f);

    g.setColour(isOn ? Theme::text : Theme::dimText);
    g.setFont(juce::FontOptions(15.0f));
    g.drawText(button.getButtonText(), area.withTrimmedLeft(8.0f), juce::Justification::centredLeft);
}

void NeonLookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                       float sliderPosition, float, float,
                                       juce::Slider::SliderStyle, juce::Slider& slider)
{
    const auto centreY = static_cast<float>(y) + static_cast<float>(height) * 0.5f;
    const auto left = static_cast<float>(x);
    const auto right = static_cast<float>(x + width);

    g.setColour(Theme::outline);
    g.drawLine(left, centreY, right, centreY, 3.0f);

    if (!slider.isEnabled())
        return;

    juce::Path filled;
    filled.startNewSubPath(left, centreY);
    filled.lineTo(juce::jmax(left + 0.1f, sliderPosition), centreY);
    Theme::drawGlowingLine(g, filled, Theme::accent, 3.0f);

    const auto radius = slider.isMouseOverOrDragging() ? 8.0f : 6.0f;
    g.setColour(Theme::text);
    g.fillEllipse(sliderPosition - radius, centreY - radius, radius * 2.0f, radius * 2.0f);
}

void NeonLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                       float proportion, float startAngle, float endAngle, juce::Slider& slider)
{
    const auto area = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(9.0f);
    const auto radius = juce::jmin(area.getWidth(), area.getHeight()) * 0.5f;
    const auto centre = area.getCentre();
    const auto angle = startAngle + proportion * (endAngle - startAngle);

    const auto isBipolar = slider.getMinimum() < 0.0;
    const auto arcStart = isBipolar ? (startAngle + endAngle) * 0.5f : startAngle;

    juce::Path track;
    track.addCentredArc(centre.x, centre.y, radius, radius, 0.0f, startAngle, endAngle, true);
    g.setColour(Theme::outline);
    g.strokePath(track, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    if (std::abs(angle - arcStart) > 0.01f)
    {
        juce::Path value;
        value.addCentredArc(centre.x, centre.y, radius, radius, 0.0f, arcStart, angle, true);
        Theme::drawGlowingLine(g, value, Theme::accent, 3.0f);
    }

    const auto ballCentre = centre.getPointOnCircumference(radius, angle);
    const auto ballRadius = slider.isMouseOverOrDragging() ? 8.0f : 6.5f;
    const auto ball = juce::Rectangle<float>(ballRadius * 2.0f, ballRadius * 2.0f).withCentre(ballCentre);

    g.setColour(Theme::accent.withAlpha(0.25f));
    g.fillEllipse(ball.expanded(3.0f));
    g.setColour(Theme::text);
    g.fillEllipse(ball);
}
