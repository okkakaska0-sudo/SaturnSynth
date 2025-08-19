/*
==============================================================================
VUMeter.cpp
VocalSaturator Pro - VU Meter Component Implementation

Professional VU meter with smooth animation
==============================================================================
*/

#include "VUMeter.h"
#include "../LookAndFeel/LookAndFeel.h"

VUMeter::VUMeter(Type meterType) : type(meterType)
{
    startTimerHz(30); // 30 FPS for smooth animation
}

void VUMeter::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    
    // Draw background
    g.setColour(VocalSaturatorLookAndFeel::backgroundColour.brighter(0.1f));
    g.fillRoundedRectangle(bounds, 2.0f);
    
    // Draw border
    g.setColour(VocalSaturatorLookAndFeel::goldColour.withAlpha(0.3f));
    g.drawRoundedRectangle(bounds, 2.0f, 1.0f);
    
    // Convert level to dB and normalize for display
    const float minDb = -60.0f;
    const float maxDb = 0.0f;
    
    auto levelToHeight = [&](float level) -> float
    {
        if (level <= 0.0f) return 0.0f;
        
        float db = 20.0f * std::log10(level);
        db = juce::jlimit(minDb, maxDb, db);
        
        return (db - minDb) / (maxDb - minDb);
    };
    
    float currentLevelHeight = levelToHeight(currentLevel);
    float peakLevelHeight = levelToHeight(peakLevel);
    
    // Draw meter bars
    auto meterArea = bounds.reduced(2.0f);
    const int numBars = 20;
    const float barHeight = meterArea.getHeight() / numBars;
    const float barSpacing = 1.0f;
    
    for (int i = 0; i < numBars; ++i)
    {
        float barY = meterArea.getBottom() - (i + 1) * barHeight;
        auto barRect = juce::Rectangle<float>(meterArea.getX(), barY, 
                                            meterArea.getWidth(), barHeight - barSpacing);
        
        float barLevel = static_cast<float>(i) / numBars;
        bool isLit = barLevel <= currentLevelHeight;
        bool isPeak = (i == static_cast<int>(peakLevelHeight * numBars)) && peakHoldCounter > 0;
        
        if (isLit || isPeak)
        {
            g.setColour(getBarColour(barLevel));
            g.fillRoundedRectangle(barRect, 1.0f);
        }
        else
        {
            g.setColour(VocalSaturatorLookAndFeel::backgroundColour.brighter(0.2f));
            g.fillRoundedRectangle(barRect, 1.0f);
        }
    }
    
    // Draw scale markings
    g.setColour(VocalSaturatorLookAndFeel::textColour.withAlpha(0.5f));
    g.setFont(juce::Font(juce::FontOptions(8.0f)));
    
    // Draw dB markers
    const float dbMarkers[] = { -60, -40, -20, -6, 0 };
    for (auto db : dbMarkers)
    {
        float normalizedPos = (db - minDb) / (maxDb - minDb);
        float y = meterArea.getBottom() - normalizedPos * meterArea.getHeight();
        
        // Small tick mark (drawn outside the main bounds)
        g.drawHorizontalLine(static_cast<int>(y), bounds.getRight() + 2, bounds.getRight() + 6);
        
        // dB label (only for main markers)
        if (juce::approximatelyEqual(db, -60.0f) || juce::approximatelyEqual(db, -20.0f) || juce::approximatelyEqual(db, 0.0f))
        {
            juce::String dbText = juce::approximatelyEqual(db, 0.0f) ? "0" : juce::String(static_cast<int>(db));
            auto textRect = juce::Rectangle<int>(static_cast<int>(bounds.getRight() + 8), 
                                               static_cast<int>(y - 6), 20, 12);
            g.drawText(dbText, textRect, juce::Justification::centredLeft);
        }
    }
}

void VUMeter::resized()
{
    // Nothing to resize in this simple meter
}

void VUMeter::timerCallback()
{
    float newTargetLevel = targetLevel.load();
    
    // Smooth the level
    currentLevel = currentLevel * smoothingFactor + newTargetLevel * (1.0f - smoothingFactor);
    
    // Update peak
    if (newTargetLevel > peakLevel)
    {
        peakLevel = newTargetLevel;
        peakHoldCounter = peakHoldTime;
    }
    else
    {
        if (peakHoldCounter > 0)
        {
            --peakHoldCounter;
        }
        else
        {
            peakLevel = peakLevel * peakSmoothingFactor;
        }
    }
    
    repaint();
}

void VUMeter::setLevel(float newLevel)
{
    targetLevel.store(juce::jlimit(0.0f, 1.0f, newLevel));
}

juce::Colour VUMeter::getBarColour(float level) const
{
    // Green to yellow to red gradient
    if (level < 0.7f)
    {
        // Green zone
        return juce::Colour::fromHSV(0.33f, 0.8f, 0.9f, 1.0f);
    }
    else if (level < 0.85f)
    {
        // Yellow zone
        return juce::Colour::fromHSV(0.16f, 0.9f, 0.9f, 1.0f);
    }
    else
    {
        // Red zone
        return juce::Colour::fromHSV(0.0f, 0.9f, 0.9f, 1.0f);
    }
}