#include "IconButton.h"
#include "Theme.h"

static void addArrowHead(juce::Path& path, float x, float y)
{
    path.startNewSubPath(x - 3.0f, y - 3.0f);
    path.lineTo(x, y);
    path.lineTo(x - 3.0f, y + 3.0f);
}

static juce::Path makeIcon(Icon icon)
{
    juce::Path path;

    switch (icon)
    {
        case Icon::previous:
            path.addRectangle(5.0f, 6.0f, 2.0f, 12.0f);
            path.addTriangle(19.0f, 6.0f, 19.0f, 18.0f, 9.0f, 12.0f);
            break;

        case Icon::play:
            path.addTriangle(8.0f, 5.0f, 8.0f, 19.0f, 19.0f, 12.0f);
            break;

        case Icon::pause:
            path.addRectangle(7.0f, 5.0f, 3.5f, 14.0f);
            path.addRectangle(13.5f, 5.0f, 3.5f, 14.0f);
            break;

        case Icon::next:
            path.addTriangle(5.0f, 6.0f, 5.0f, 18.0f, 15.0f, 12.0f);
            path.addRectangle(17.0f, 6.0f, 2.0f, 12.0f);
            break;

        case Icon::shuffle:
            path.startNewSubPath(3.0f, 7.0f);
            path.lineTo(8.0f, 7.0f);
            path.lineTo(15.0f, 17.0f);
            path.lineTo(20.0f, 17.0f);
            path.startNewSubPath(3.0f, 17.0f);
            path.lineTo(8.0f, 17.0f);
            path.lineTo(15.0f, 7.0f);
            path.lineTo(20.0f, 7.0f);
            addArrowHead(path, 21.0f, 7.0f);
            addArrowHead(path, 21.0f, 17.0f);
            break;

        case Icon::repeat:
            path.startNewSubPath(20.0f, 13.0f);
            path.lineTo(20.0f, 18.0f);
            path.lineTo(4.0f, 18.0f);
            path.lineTo(4.0f, 7.0f);
            path.lineTo(18.0f, 7.0f);
            addArrowHead(path, 19.0f, 7.0f);
            break;
    }

    return path;
}

IconButton::IconButton(const juce::String& name, Icon iconToShow)
    : juce::Button(name), icon(iconToShow)
{
    setTooltip(name);
    setTitle(name);
}

void IconButton::setIcon(Icon newIcon)
{
    icon = newIcon;
    repaint();
}

void IconButton::setBadge(const juce::String& newBadge)
{
    badge = newBadge;
    repaint();
}

void IconButton::setProminent(bool shouldBeProminent)
{
    prominent = shouldBeProminent;
    repaint();
}

void IconButton::paintButton(juce::Graphics& g, bool highlighted, bool down)
{
    const auto bounds = getLocalBounds().toFloat();
    const auto side = juce::jmin(bounds.getWidth(), bounds.getHeight()) - 4.0f;
    const auto circle = bounds.withSizeKeepingCentre(side, side);

    auto colour = getToggleState() || prominent ? Theme::accent : Theme::text;

    if (!isEnabled())
        colour = Theme::dimText.withAlpha(0.5f);

    if (prominent)
    {
        juce::Path ring;
        ring.addEllipse(circle.reduced(4.0f));

        g.setColour(colour.withAlpha(down ? 0.3f : 0.12f));
        g.fillPath(ring);
        Theme::drawGlowingLine(g, ring, colour, 1.5f);
    }
    else if (highlighted || down)
    {
        g.setColour(down ? Theme::outline : Theme::raised);
        g.fillEllipse(circle);
    }

    const auto scale = side * (prominent ? 0.5f : 0.6f) / 24.0f;
    const auto toButton = juce::AffineTransform::translation(-12.0f, -12.0f)
                              .scaled(scale)
                              .translated(bounds.getCentre());

    const auto path = makeIcon(icon);
    g.setColour(colour);

    if (icon == Icon::shuffle || icon == Icon::repeat)
        g.strokePath(path, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded),
                     toButton);
    else
        g.fillPath(path, toButton);

    if (badge.isNotEmpty())
    {
        g.setFont(juce::FontOptions(12.0f, juce::Font::bold));
        g.drawText(badge, bounds, juce::Justification::centred);
    }
}
