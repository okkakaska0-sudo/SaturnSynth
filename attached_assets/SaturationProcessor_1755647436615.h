/*
==============================================================================
SaturationProcessor.h
VocalSaturator Pro - Saturation algorithms header

8 professional saturation algorithms based on provided implementation
==============================================================================
*/

#pragma once

#include <cmath>
#include <algorithm>

enum class SaturationMode {
    A = 0,      // Punchy - SSL console saturation
    N,          // Neutral - tape saturation  
    E,          // Even - tube preamp with even harmonics
    T,          // Triode - classic 12AX7 triode warmth
    P,          // Pentode - aggressive pentode harmonics
    V,          // Vintage - vintage console
    VOCAL,      // Vocal - optimized for vocals
    HARMONIC    // Harmonic - harmonic exciter
};

class SaturationProcessor {
public:
    SaturationProcessor() = default;
    ~SaturationProcessor() = default;
    
    // Main processing function
    static float processSample(float sample, float drive, SaturationMode mode);
    
    // Tone control
    static float applyToneControl(float sample, float tone);

private:
    // Individual saturation algorithms
    static float processMode_A(float sample, float drive);
    static float processMode_N(float sample, float drive);
    static float processMode_E(float sample, float drive);
    static float processMode_T(float sample, float drive);
    static float processMode_P(float sample, float drive);
    static float processMode_V(float sample, float drive);
    static float processMode_VOCAL(float sample, float drive);
    static float processMode_HARMONIC(float sample, float drive);
    
    // Helper functions
    static float softClip(float sample);
    static float hardClip(float sample);
};
