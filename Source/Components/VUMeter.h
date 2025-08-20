/*
==============================================================================
VUMeter.h
VocalSaturator Pro - VU Meter Component

Professional VU meter with smooth animation
==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_graphics/juce_graphics.h>

class VUMeter : public juce::Component,
                public juce::Timer
{
public:
    enum class Type
    {
        Input,
        Output
    };
    
    VUMeter(Type meterType);
    ~VUMeter() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;
    
    void setLevel(float newLevel);

private:
    Type type;
    
    std::atomic<float> targetLevel { 0.0f };
    float currentLevel = 0.0f;
    float peakLevel = 0.0f;
    
    // Peak hold timer
    int peakHoldCounter = 0;
    static const int peakHoldTime = 30; // frames
    
    // Smoothing
    static constexpr float smoothingFactor = 0.8f;
    static constexpr float peakSmoothingFactor = 0.95f;
    
    // Colors
    juce::Colour getBarColour(float level) const;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VUMeter)
};