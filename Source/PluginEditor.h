/*
==============================================================================
PluginEditor.h
VocalSaturator Pro - GUI Editor Header

Professional dark theme with gold accents, 720x480 size
==============================================================================
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_graphics/juce_graphics.h>
#include "PluginProcessor.h"
#include "LookAndFeel/LookAndFeel.h"
#include "Components/KnobComponent.h"
#include "Components/VUMeter.h"
#include "Components/SaturationVisualization.h"

//==============================================================================
class VocalSaturatorProAudioProcessorEditor : public juce::AudioProcessorEditor,
                                              public juce::Timer
{
public:
    VocalSaturatorProAudioProcessorEditor (VocalSaturatorProAudioProcessor&);
    ~VocalSaturatorProAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;

private:
    VocalSaturatorProAudioProcessor& audioProcessor;
    
    // Look and feel
    VocalSaturatorLookAndFeel lookAndFeel;
    
    // Header
    juce::Label titleLabel;
    
    // Main controls
    std::unique_ptr<KnobComponent> driveKnob;
    std::unique_ptr<KnobComponent> toneKnob;
    std::unique_ptr<KnobComponent> outputKnob;
    std::unique_ptr<KnobComponent> mixKnob;
    std::unique_ptr<KnobComponent> highCutKnob;
    
    // Mode selector
    juce::ComboBox modeComboBox;
    juce::Label modeLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> modeAttachment;
    
    // Oversampling selector
    juce::ComboBox oversamplingComboBox;
    juce::Label oversamplingLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> oversamplingAttachment;
    
    // Bypass button
    juce::TextButton bypassButton;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment;
    
    // VU Meters
    std::unique_ptr<VUMeter> inputMeter;
    std::unique_ptr<VUMeter> outputMeter;
    juce::Label inputMeterLabel;
    juce::Label outputMeterLabel;
    
    // Saturation Visualization
    std::unique_ptr<SaturationVisualization> saturationVisualization;
    
    // Background elements
    void drawBackground(juce::Graphics& g);
    void drawLogo(juce::Graphics& g);
    void drawModeDescription(juce::Graphics& g);
    
    // Mode descriptions
    juce::String getCurrentModeDescription() const;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VocalSaturatorProAudioProcessorEditor)
};
