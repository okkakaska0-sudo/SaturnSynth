/*
==============================================================================
Parameters.h
VocalSaturator Pro - Parameter definitions for JUCE

Parameter definitions with normalized values for JUCE AudioProcessorValueTreeState
==============================================================================
*/

#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_core/juce_core.h>

// Parameter identifiers
namespace ParameterIDs {
    const juce::String drive = "drive";
    const juce::String tone = "tone";
    const juce::String output = "output";
    const juce::String mix = "mix";
    const juce::String mode = "mode";
    const juce::String bypass = "bypass";
    const juce::String oversampling = "oversampling";
    const juce::String highCut = "highcut";
}

// Create parameter layout for JUCE AudioProcessorValueTreeState
inline juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> parameters;
    
    // DRIVE (1.0 - 10.0)
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParameterIDs::drive,
        "Drive",
        juce::NormalisableRange<float>(1.0f, 10.0f, 0.1f),
        2.3f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value, 1); }
    ));
    
    // TONE (-10.0 - 10.0)
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParameterIDs::tone,
        "Tone",
        juce::NormalisableRange<float>(-10.0f, 10.0f, 0.1f),
        -0.8f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { 
            return juce::String(value >= 0 ? "+" : "") + juce::String(value, 1); 
        }
    ));
    
    // OUTPUT (-20.0 - 20.0 dB)
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParameterIDs::output,
        "Output",
        juce::NormalisableRange<float>(-20.0f, 20.0f, 0.1f),
        0.0f,
        "dB",
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { 
            return juce::String(value >= 0 ? "+" : "") + juce::String(value, 1) + " dB"; 
        }
    ));
    
    // MIX (0 - 100%)
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParameterIDs::mix,
        "Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f),
        100.0f,
        "%",
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String((int)value) + "%"; }
    ));
    
    // MODE (8 saturation modes)
    juce::StringArray modeChoices = { "A - Punchy", "N - Neutral", "E - Even", 
                                     "T - Triode", "P - Pentode", "V - Vintage",
                                     "VOCAL", "HARMONIC" };
    parameters.push_back(std::make_unique<juce::AudioParameterChoice>(
        ParameterIDs::mode,
        "Mode",
        modeChoices,
        0
    ));
    
    // BYPASS
    parameters.push_back(std::make_unique<juce::AudioParameterBool>(
        ParameterIDs::bypass,
        "Bypass",
        false
    ));
    
    // OVERSAMPLING
    juce::StringArray oversamplingChoices = { "Off", "2x", "4x", "8x" };
    parameters.push_back(std::make_unique<juce::AudioParameterChoice>(
        ParameterIDs::oversampling,
        "Oversampling",
        oversamplingChoices,
        1  // Default to 2x
    ));
    
    // HIGH CUT (1000 - 20000 Hz)
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParameterIDs::highCut,
        "High Cut",
        juce::NormalisableRange<float>(1000.0f, 20000.0f, 100.0f),
        12000.0f,
        "Hz",
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { 
            if (value >= 1000.0f) {
                return juce::String(value / 1000.0f, 1) + " kHz";
            }
            return juce::String((int)value) + " Hz";
        }
    ));
    
    return { parameters.begin(), parameters.end() };
}

// Utility functions for parameter conversion
namespace ParameterUtils {
    // Convert oversampling choice to factor
    inline int oversamplingChoiceToFactor(int choice) {
        const int factors[] = { 1, 2, 4, 8 };
        return (choice >= 0 && choice < 4) ? factors[choice] : 1;
    }
    
    // Convert dB to linear gain
    inline float dbToGain(float db) {
        return std::pow(10.0f, db / 20.0f);
    }
    
    // Convert linear gain to dB
    inline float gainToDb(float gain) {
        return 20.0f * std::log10(std::max(gain, 0.00001f));
    }
}