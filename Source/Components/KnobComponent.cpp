/*
==============================================================================
KnobComponent.cpp
VocalSaturator Pro - Custom Knob Component Implementation

Professional knob with label and value display
==============================================================================
*/

#include "KnobComponent.h"
#include "../LookAndFeel/LookAndFeel.h"

KnobComponent::KnobComponent(juce::AudioProcessorValueTreeState& vts,
                           const juce::String& paramID,
                           const juce::String& labelText)
    : valueTreeState(vts), parameterID(paramID)
{
    // Setup knob
    knob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    knob.setPopupDisplayEnabled(false, false, this);
    knob.setDoubleClickReturnValue(true, 0.0);
    addAndMakeVisible(knob);
    
    // Setup label
    label.setText(labelText, juce::dontSendNotification);
    label.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, VocalSaturatorLookAndFeel::textColour);
    addAndMakeVisible(label);
    
    // Setup value label
    valueLabel.setText("0.0", juce::dontSendNotification);
    valueLabel.setFont(juce::Font(juce::FontOptions(10.0f)));
    valueLabel.setJustificationType(juce::Justification::centred);
    valueLabel.setColour(juce::Label::textColourId, VocalSaturatorLookAndFeel::goldColour);
    addAndMakeVisible(valueLabel);
    
    // Create attachment
    knobAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        valueTreeState, parameterID, knob);
    
    // Setup value change callback
    knob.onValueChange = [this]() { updateValueDisplay(); };
    
    // Initial value display
    updateValueDisplay();
}

void KnobComponent::paint(juce::Graphics& g)
{
    // Draw background circle
    auto bounds = getLocalBounds().toFloat();
    auto knobArea = bounds.removeFromTop(bounds.getHeight() * 0.7f).reduced(4.0f);
    
    g.setColour(VocalSaturatorLookAndFeel::backgroundColour.brighter(0.05f));
    g.fillEllipse(knobArea);
    
    g.setColour(VocalSaturatorLookAndFeel::goldColour.withAlpha(0.2f));
    g.drawEllipse(knobArea, 1.0f);
}

void KnobComponent::resized()
{
    auto bounds = getLocalBounds();
    
    // Knob takes top 70%
    auto knobArea = bounds.removeFromTop(static_cast<int>(bounds.getHeight() * 0.7f));
    knob.setBounds(knobArea);
    
    // Label and value share remaining space
    bounds.removeFromTop(2); // Small spacing
    auto labelHeight = bounds.getHeight() / 2;
    
    label.setBounds(bounds.removeFromTop(labelHeight));
    valueLabel.setBounds(bounds);
}

void KnobComponent::updateValueDisplay()
{
    float value = static_cast<float>(knob.getValue());
    
    // Format value based on parameter type
    if (parameterID == "drive")
    {
        valueLabel.setText(juce::String(value, 1), juce::dontSendNotification);
    }
    else if (parameterID == "tone")
    {
        juce::String text = value >= 0 ? "+" : "";
        text += juce::String(value, 1);
        valueLabel.setText(text, juce::dontSendNotification);
    }
    else if (parameterID == "output")
    {
        juce::String text = value >= 0 ? "+" : "";
        text += juce::String(value, 1) + " dB";
        valueLabel.setText(text, juce::dontSendNotification);
    }
    else if (parameterID == "mix")
    {
        valueLabel.setText(juce::String(static_cast<int>(value)) + "%", juce::dontSendNotification);
    }
    else if (parameterID == "highcut")
    {
        if (value >= 1000.0f)
        {
            valueLabel.setText(juce::String(value / 1000.0f, 1) + " kHz", juce::dontSendNotification);
        }
        else
        {
            valueLabel.setText(juce::String(static_cast<int>(value)) + " Hz", juce::dontSendNotification);
        }
    }
    else
    {
        valueLabel.setText(juce::String(value, 2), juce::dontSendNotification);
    }
}