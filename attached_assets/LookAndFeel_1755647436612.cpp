/*
==============================================================================
LookAndFeel.cpp
VocalSaturator Pro - Custom Look and Feel Implementation

Professional dark theme with gold accents
==============================================================================
*/

#include "LookAndFeel.h"

// Color definitions
const juce::Colour VocalSaturatorLookAndFeel::backgroundColour = juce::Colour(0xff1a1a1a);
const juce::Colour VocalSaturatorLookAndFeel::knobColour = juce::Colour(0xff2d2d2d);
const juce::Colour VocalSaturatorLookAndFeel::goldColour = juce::Colour(0xffd4af37);
const juce::Colour VocalSaturatorLookAndFeel::textColour = juce::Colour(0xffc0c0c0);
const juce::Colour VocalSaturatorLookAndFeel::highlightColour = juce::Colour(0xff4d4d4d);
const juce::Colour VocalSaturatorLookAndFeel::buttonColour = juce::Colour(0xff333333);

VocalSaturatorLookAndFeel::VocalSaturatorLookAndFeel()
{
    // Set default colors
    setColour(juce::Slider::thumbColourId, goldColour);
    setColour(juce::Slider::trackColourId, knobColour);
    setColour(juce::Slider::backgroundColourId, backgroundColour);
    setColour(juce::Slider::rotarySliderFillColourId, goldColour);
    setColour(juce::Slider::rotarySliderOutlineColourId, knobColour);
    
    setColour(juce::ComboBox::backgroundColourId, knobColour);
    setColour(juce::ComboBox::textColourId, textColour);
    setColour(juce::ComboBox::outlineColourId, goldColour.withAlpha(0.5f));
    setColour(juce::ComboBox::buttonColourId, goldColour);
    setColour(juce::ComboBox::arrowColourId, goldColour);
    
    setColour(juce::TextButton::buttonColourId, buttonColour);
    setColour(juce::TextButton::buttonOnColourId, goldColour.darker());
    setColour(juce::TextButton::textColourOffId, textColour);
    setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    
    setColour(juce::Label::textColourId, textColour);
    
    setColour(juce::PopupMenu::backgroundColourId, backgroundColour.brighter());
    setColour(juce::PopupMenu::textColourId, textColour);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, goldColour);
    setColour(juce::PopupMenu::highlightedTextColourId, juce::Colours::black);
}

void VocalSaturatorLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                               float sliderPosProportional, float rotaryStartAngle,
                                               float rotaryEndAngle, juce::Slider& slider)
{
    (void)slider; // Suppress unused parameter warning
    auto bounds = juce::Rectangle<float>(x, y, width, height).reduced(4.0f);
    auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto centreX = bounds.getCentreX();
    auto centreY = bounds.getCentreY();
    
    auto rx = centreX - radius;
    auto ry = centreY - radius;
    auto rw = radius * 2.0f;
    auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
    
    // Draw outer ring
    g.setColour(knobColour);
    g.fillEllipse(rx, ry, rw, rw);
    
    // Draw gold accent ring
    g.setColour(goldColour.withAlpha(0.8f));
    g.drawEllipse(rx + 2, ry + 2, rw - 4, rw - 4, 2.0f);
    
    // Draw inner knob
    auto innerRadius = radius * 0.7f;
    auto innerRx = centreX - innerRadius;
    auto innerRy = centreY - innerRadius;
    auto innerRw = innerRadius * 2.0f;
    
    juce::ColourGradient gradient(knobColour.brighter(0.3f), centreX, innerRy,
                                 knobColour.darker(0.2f), centreX, innerRy + innerRw, false);
    g.setGradientFill(gradient);
    g.fillEllipse(innerRx, innerRy, innerRw, innerRw);
    
    // Draw indicator line
    juce::Path indicatorPath;
    auto indicatorLength = radius * 0.6f;
    auto indicatorThickness = 3.0f;
    
    indicatorPath.addRectangle(-indicatorThickness * 0.5f, -indicatorLength + 5, 
                              indicatorThickness, indicatorLength);
    
    g.setColour(goldColour);
    g.fillPath(indicatorPath, juce::AffineTransform::rotation(angle).translated(centreX, centreY));
    
    // Draw center dot
    g.setColour(goldColour.darker());
    g.fillEllipse(centreX - 3, centreY - 3, 6, 6);
}

void VocalSaturatorLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                                   const juce::Colour& buttonBgColour,
                                                   bool shouldDrawButtonAsHighlighted,
                                                   bool shouldDrawButtonAsDown)
{
    (void)buttonBgColour; // Suppress unused parameter warning
    auto bounds = button.getLocalBounds().toFloat();
    
    auto baseColour = button.getToggleState() ? goldColour.darker() : buttonColour;
    
    if (shouldDrawButtonAsHighlighted)
        baseColour = baseColour.brighter(0.1f);
    
    if (shouldDrawButtonAsDown)
        baseColour = baseColour.darker(0.1f);
    
    // Draw button background with rounded corners
    g.setColour(baseColour);
    g.fillRoundedRectangle(bounds, 4.0f);
    
    // Draw border
    g.setColour(goldColour.withAlpha(0.6f));
    g.drawRoundedRectangle(bounds, 4.0f, 1.5f);
    
    // Draw subtle inner glow
    if (button.getToggleState())
    {
        g.setColour(goldColour.withAlpha(0.3f));
        g.fillRoundedRectangle(bounds.reduced(2.0f), 2.0f);
    }
}

void VocalSaturatorLookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown,
                                           int buttonX, int buttonY, int buttonW, int buttonH,
                                           juce::ComboBox& comboBox)
{
    (void)width; (void)height; (void)isButtonDown; // Suppress unused parameter warnings
    auto bounds = comboBox.getLocalBounds().toFloat();
    
    // Draw background
    g.setColour(knobColour);
    g.fillRoundedRectangle(bounds, 3.0f);
    
    // Draw border
    g.setColour(goldColour.withAlpha(comboBox.isEnabled() ? 0.8f : 0.3f));
    g.drawRoundedRectangle(bounds, 3.0f, 1.0f);
    
    // Draw arrow
    auto arrowX = buttonX + buttonW * 0.3f;
    auto arrowY = buttonY + buttonH * 0.45f;
    auto arrowW = buttonW * 0.4f;
    auto arrowH = buttonH * 0.1f;
    
    if (comboBox.isEnabled())
    {
        juce::Path arrow;
        arrow.startNewSubPath(arrowX, arrowY);
        arrow.lineTo(arrowX + arrowW * 0.5f, arrowY + arrowH);
        arrow.lineTo(arrowX + arrowW, arrowY);
        arrow.closeSubPath();
        
        g.setColour(goldColour);
        g.fillPath(arrow);
    }
}

void VocalSaturatorLookAndFeel::drawPopupMenuBackground(juce::Graphics& g, int width, int height)
{
    g.fillAll(backgroundColour.brighter(0.1f));
    g.setColour(goldColour.withAlpha(0.6f));
    g.drawRect(0, 0, width, height, 1);
}

void VocalSaturatorLookAndFeel::drawPopupMenuItem(juce::Graphics& g, const juce::Rectangle<int>& area,
                                                bool isSeparator, bool isActive, bool isHighlighted,
                                                bool isTicked, bool hasSubMenu, const juce::String& text,
                                                const juce::String& shortcutKeyText,
                                                const juce::Drawable* icon, const juce::Colour* textColourToUse)
{
    (void)isTicked; (void)shortcutKeyText; (void)icon; (void)textColourToUse; // Suppress unused parameter warnings
    if (isSeparator)
    {
        g.setColour(textColour.withAlpha(0.3f));
        g.drawHorizontalLine(area.getCentreY(), area.getX() + 10, area.getRight() - 10);
        return;
    }
    
    if (isHighlighted && isActive)
    {
        g.setColour(goldColour.withAlpha(0.8f));
        g.fillRect(area);
    }
    
    auto menuTextColour = isHighlighted ? juce::Colours::black : VocalSaturatorLookAndFeel::textColour;
    
    if (!isActive)
        menuTextColour = menuTextColour.withAlpha(0.5f);
    
    g.setColour(menuTextColour);
    g.setFont(getCustomLabelFont());
    
    auto textArea = area.reduced(10, 0);
    g.drawText(text, textArea, juce::Justification::centredLeft, true);
    
    if (hasSubMenu)
    {
        auto arrowArea = area.toFloat().removeFromRight(15).reduced(5);
        juce::Path arrow;
        arrow.addTriangle(arrowArea.getX(), arrowArea.getCentreY() - 3,
                         arrowArea.getX(), arrowArea.getCentreY() + 3,
                         arrowArea.getRight(), arrowArea.getCentreY());
        g.fillPath(arrow);
    }
}

void VocalSaturatorLookAndFeel::drawLabel(juce::Graphics& g, juce::Label& label)
{
    g.fillAll(label.findColour(juce::Label::backgroundColourId));
    
    if (!label.isBeingEdited())
    {
        auto alpha = label.isEnabled() ? 1.0f : 0.5f;
        const juce::Font font(getCustomLabelFont());
        
        g.setColour(label.findColour(juce::Label::textColourId).withMultipliedAlpha(alpha));
        g.setFont(font);
        
        auto textArea = label.getLocalBounds();
        g.drawFittedText(label.getText(), textArea, label.getJustificationType(),
                        juce::jmax(1, (int)(textArea.getHeight() / font.getHeight())),
                        label.getMinimumHorizontalScale());
    }
}

juce::Font VocalSaturatorLookAndFeel::getKnobFont()
{
    return juce::Font(juce::FontOptions(11.0f, juce::Font::bold));
}

juce::Font VocalSaturatorLookAndFeel::getCustomLabelFont()
{
    return juce::Font(juce::FontOptions(12.0f));
}