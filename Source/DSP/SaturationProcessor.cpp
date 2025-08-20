/*
==============================================================================
SaturationProcessor.cpp
VocalSaturator Pro - Saturation algorithms implementation

8 professional saturation algorithms based on provided implementation
==============================================================================
*/

#include "SaturationProcessor.h"

float SaturationProcessor::processSample(float sample, float drive, SaturationMode mode)
{
    switch (mode) {
        case SaturationMode::A:
            return processMode_A(sample, drive);
        case SaturationMode::N:
            return processMode_N(sample, drive);
        case SaturationMode::E:
            return processMode_E(sample, drive);
        case SaturationMode::T:
            return processMode_T(sample, drive);
        case SaturationMode::P:
            return processMode_P(sample, drive);
        case SaturationMode::V:
            return processMode_V(sample, drive);
        case SaturationMode::VOCAL:
            return processMode_VOCAL(sample, drive);
        case SaturationMode::HARMONIC:
            return processMode_HARMONIC(sample, drive);
        default:
            return sample;
    }
}

float SaturationProcessor::applyToneControl(float sample, float tone)
{
    if (tone > 0.0f) {
        // High-shelf boost
        return sample * (1.0f + tone * 0.03f);
    } else {
        // High-cut
        return sample * (1.0f + tone * 0.02f);
    }
}

// A: Punchy - SSL console saturation
float SaturationProcessor::processMode_A(float sample, float drive)
{
    const float x = sample * drive * 0.8f;
    const float sign = (x >= 0.0f) ? 1.0f : -1.0f;
    const float abs_x = std::abs(x);
    
    // Decapitator-style asymmetric clipping
    if (abs_x < 0.3f) {
        return x * (1.0f + 0.2f * abs_x);
    } else if (abs_x < 0.7f) {
        return sign * (0.3f + 0.7f * std::tanh((abs_x - 0.3f) * 3.0f));
    } else {
        return sign * std::tanh(abs_x) * 0.95f;
    }
}

// N: Neutral - tape saturation
float SaturationProcessor::processMode_N(float sample, float drive)
{
    const float x = sample * drive * 0.7f;
    const float abs_x = std::abs(x);
    
    // Tape saturation curve
    if (abs_x < 0.5f) {
        return x * (1.0f + 0.1f * abs_x * abs_x);
    } else {
        const float sign = (x >= 0.0f) ? 1.0f : -1.0f;
        return sign * (0.5f + 0.5f * std::tanh((abs_x - 0.5f) * 2.0f));
    }
}

// E: Even - tube preamp with even harmonics
float SaturationProcessor::processMode_E(float sample, float drive)
{
    const float x = sample * drive * 0.6f;
    const float x2 = x * x;
    const float x3 = x2 * x;
    
    // Tube-style polynomial with even harmonics
    return x + 0.15f * x2 * ((x >= 0.0f) ? 1.0f : -1.0f) + 0.05f * x3;
}

// T: Triode - classic 12AX7 triode warmth
float SaturationProcessor::processMode_T(float sample, float drive)
{
    const float x = sample * drive * 0.5f;
    const float abs_x = std::abs(x);
    
    // Triode transfer function approximation
    const float processed = x * (1.2f - 0.4f * abs_x + 0.1f * abs_x * abs_x);
    return std::tanh(processed) * 0.9f;
}

// P: Pentode - aggressive pentode harmonics
float SaturationProcessor::processMode_P(float sample, float drive)
{
    const float x = sample * drive * 0.8f;
    const float abs_x = std::abs(x);
    const float sign = (x >= 0.0f) ? 1.0f : -1.0f;
    
    // Pentode-style with odd harmonics
    float processed = x;
    if (abs_x > 0.1f) {
        processed += 0.2f * sign * std::pow(abs_x, 1.5f);
    }
    if (abs_x > 0.4f) {
        processed += 0.1f * sign * std::pow(abs_x, 2.5f);
    }
    
    return std::tanh(processed * 1.3f) * 0.85f;
}

// V: Vintage - vintage console
float SaturationProcessor::processMode_V(float sample, float drive)
{
    const float x = sample * drive * 0.6f;
    
    // Vintage console saturation with soft clipping
    const float soft_clip = std::atan(x * 1.8f) * 0.7f;
    const float hard_limit = std::tanh(x * 2.5f) * 0.3f;
    
    return soft_clip + hard_limit;
}

// VOCAL: Optimized for vocals
float SaturationProcessor::processMode_VOCAL(float sample, float drive)
{
    const float x = sample * drive * 0.7f;
    const float abs_x = std::abs(x);
    const float sign = (x >= 0.0f) ? 1.0f : -1.0f;
    
    // Vocal-optimized saturation with midrange emphasis
    float processed = x;
    
    // Add presence boost around vocal frequencies
    if (abs_x > 0.05f) {
        processed += 0.1f * sign * std::sin(abs_x * 8.0f) * abs_x;
    }
    
    // Soft saturation for musicality
    processed = std::tanh(processed * 1.5f) * 0.8f;
    
    // Subtle harmonic enhancement
    processed += 0.05f * std::sin(x * 3.0f) * abs_x;
    
    return processed;
}

// HARMONIC: Harmonic exciter
float SaturationProcessor::processMode_HARMONIC(float sample, float drive)
{
    const float x = sample * drive * 0.6f;
    const float abs_x = std::abs(x);
    
    // Base saturation
    float processed = std::tanh(x * 1.2f);
    
    // Add harmonics
    if (abs_x > 0.02f) {
        processed += 0.08f * std::sin(x * 3.0f) * abs_x;  // 3rd harmonic
        processed += 0.05f * std::sin(x * 5.0f) * abs_x;  // 5th harmonic
        processed += 0.03f * std::sin(x * 7.0f) * abs_x;  // 7th harmonic
        processed += 0.02f * std::sin(x * 9.0f) * abs_x;  // 9th harmonic
    }
    
    return processed * 0.9f;
}

float SaturationProcessor::softClip(float sample)
{
    return std::tanh(sample);
}

float SaturationProcessor::hardClip(float sample)
{
    return std::max(-1.0f, std::min(1.0f, sample));
}
