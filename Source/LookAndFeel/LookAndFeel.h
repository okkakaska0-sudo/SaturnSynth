/*
==============================================================================
LookAndFeel.h
VocalSaturator Pro - Custom Look and Feel

Professional dark theme with gold accents
==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_graphics/juce_graphics.h>

class VocalSaturatorLookAndFeel : public juce::LookAndFeel_V4
{
public:
    VocalSaturatorLookAndFeel();
    ~VocalSaturatorLookAndFeel() override = default;

    // Colors
    static const juce::Colour backgroundColour;
    static const juce::Colour knobColour;
    static const juce::Colour goldColour;
    static const juce::Colour textColour;
    static const juce::Colour highlightColour;
    static const juce::Colour buttonColour;

    // Knob drawing
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                         float sliderPosProportional, float rotaryStartAngle,
                         float rotaryEndAngle, juce::Slider& slider) override;

    // Button drawing
    void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                             const juce::Colour& buttonBgColour,
                             bool shouldDrawButtonAsHighlighted,
                             bool shouldDrawButtonAsDown) override;

    // ComboBox drawing
    void drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown,
                     int buttonX, int buttonY, int buttonW, int buttonH,
                     juce::ComboBox& comboBox) override;

    void drawPopupMenuBackground(juce::Graphics& g, int width, int height) override;

    void drawPopupMenuItem(juce::Graphics& g, const juce::Rectangle<int>& area,
                          bool isSeparator, bool isActive, bool isHighlighted,
                          bool isTicked, bool hasSubMenu, const juce::String& text,
                          const juce::String& shortcutKeyText,
                          const juce::Drawable* icon, const juce::Colour* textColourToUse) override;

    // Label drawing
    void drawLabel(juce::Graphics& g, juce::Label& label) override;

private:
    juce::Font getKnobFont();
    juce::Font getCustomLabelFont();
};