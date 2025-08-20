/*
==============================================================================
KnobComponent.h
VocalSaturator Pro - Custom Knob Component

Professional knob with label and value display
==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>

class KnobComponent : public juce::Component
{
public:
    KnobComponent(juce::AudioProcessorValueTreeState& valueTreeState,
                  const juce::String& parameterID,
                  const juce::String& labelText);
    
    ~KnobComponent() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    // Parameter info (initialize first!)
    juce::AudioProcessorValueTreeState& valueTreeState;
    juce::String parameterID;
    
    juce::Slider knob;
    juce::Label label;
    juce::Label valueLabel;
    
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> knobAttachment;
    
    // Update value display
    void updateValueDisplay();
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KnobComponent)
};