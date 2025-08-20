/*
==============================================================================
SaturationVisualization.h
VocalSaturator Pro - Saturation Visualization Component

Real-time visualization showing input/output waveforms and saturation curves
==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_graphics/juce_graphics.h>

class VocalSaturatorProAudioProcessor;

class SaturationVisualization : public juce::Component,
                               public juce::Timer
{
public:
    SaturationVisualization(VocalSaturatorProAudioProcessor& processor);
    ~SaturationVisualization() override 
    {
        stopTimer(); // Ensure timer is stopped
    }

    void paint(juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

private:
    VocalSaturatorProAudioProcessor& audioProcessor;
    
    // Waveform data
    std::vector<float> inputWaveform;
    std::vector<float> outputWaveform;
    
    // Transfer function curve
    std::vector<juce::Point<float>> transferCurve;
    
    void updateTransferCurve();
    void drawWaveforms(juce::Graphics& g, juce::Rectangle<int> area);
    void drawTransferFunction(juce::Graphics& g, juce::Rectangle<int> area);
    void drawGrid(juce::Graphics& g, juce::Rectangle<int> area);
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SaturationVisualization)
};