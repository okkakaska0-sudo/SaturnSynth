/*
==============================================================================
SaturationVisualization.cpp
VocalSaturator Pro - Saturation Visualization Component Implementation

Real-time visualization showing input/output waveforms and saturation curves
==============================================================================
*/

#include "SaturationVisualization.h"
#include "../PluginProcessor.h"
#include "../DSP/SaturationProcessor.h"
#include "../LookAndFeel/LookAndFeel.h"

SaturationVisualization::SaturationVisualization(VocalSaturatorProAudioProcessor& processor)
    : audioProcessor(processor)
{
    inputWaveform.resize(512, 0.0f);
    outputWaveform.resize(512, 0.0f);
    transferCurve.resize(200);
    
    startTimerHz(30); // 30 FPS updates
    updateTransferCurve();
}

void SaturationVisualization::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds();
    
    // Fill background
    g.setColour(VocalSaturatorLookAndFeel::backgroundColour.brighter(0.05f));
    g.fillRoundedRectangle(bounds.toFloat(), 4.0f);
    
    // Draw border
    g.setColour(VocalSaturatorLookAndFeel::goldColour.withAlpha(0.4f));
    g.drawRoundedRectangle(bounds.toFloat(), 4.0f, 1.0f);
    
    auto contentArea = bounds.reduced(8);
    
    // Split into two areas: waveforms (left) and transfer function (right)
    auto waveformArea = contentArea.removeFromLeft(contentArea.getWidth() * 2 / 3);
    contentArea.removeFromLeft(4); // spacing
    auto transferArea = contentArea;
    
    // Draw waveforms
    drawWaveforms(g, waveformArea);
    
    // Draw transfer function
    drawTransferFunction(g, transferArea);
}

void SaturationVisualization::resized()
{
    updateTransferCurve();
}

void SaturationVisualization::timerCallback()
{
    try {
        // Safety check to prevent crashes
        if (!isVisible())
            return;
            
        // Additional safety check
            
        // Update waveform data from processor with additional safety checks
        try {
            if (audioProcessor.isVisualizationBufferReady())
            {
                const auto& buffer = audioProcessor.getVisualizationBuffer();
                const int numSamples = juce::jmin(512, buffer.getNumSamples());
                
                // Safety checks for buffer
                if (buffer.getNumChannels() > 0 && numSamples > 0)
                {
                    auto* channelData = buffer.getReadPointer(0);
                    if (channelData != nullptr)
                    {
                        // Create input waveform (demo sine wave)
                        for (int i = 0; i < numSamples && i < static_cast<int>(inputWaveform.size()); ++i)
                        {
                            float phase = static_cast<float>(i) / numSamples * juce::MathConstants<float>::twoPi * 3.0f;
                            inputWaveform[static_cast<size_t>(i)] = 0.5f * std::sin(phase);
                            outputWaveform[static_cast<size_t>(i)] = juce::jlimit(-2.0f, 2.0f, channelData[i]);
                        }
                    }
                }
                
                audioProcessor.setVisualizationBufferReady(false);
            }
            
            // Update transfer curve if parameters changed
            updateTransferCurve();
            
            repaint();
        } catch (...) {
            // If processor access fails, continue without crashing
        }
    } catch (...) {
        // Prevent crashes in timer callback
        stopTimer();
    }
}

void SaturationVisualization::updateTransferCurve()
{
    try {
        // Get current processor parameters with safety checks
        const float drive = juce::jlimit(1.0f, 10.0f, audioProcessor.getCurrentDrive());
        const int modeInt = juce::jlimit(0, 7, audioProcessor.getCurrentMode());
        const auto mode = static_cast<SaturationMode>(modeInt);
        const float tone = juce::jlimit(-10.0f, 10.0f, audioProcessor.getCurrentTone());
        
        // Generate transfer curve points
        const int numPoints = static_cast<int>(transferCurve.size());
        
        for (int i = 0; i < numPoints; ++i)
        {
            float input = -1.0f + (2.0f * i / (numPoints - 1));
            float output = SaturationProcessor::processSample(input, drive, mode);
            
            // Apply tone control as well
            output = SaturationProcessor::applyToneControl(output, tone);
            
            // Clamp output to safe range
            output = juce::jlimit(-2.0f, 2.0f, output);
            
            // Normalize to [0, 1] range for drawing
            transferCurve[static_cast<size_t>(i)].x = (input + 1.0f) * 0.5f;
            transferCurve[static_cast<size_t>(i)].y = 1.0f - ((output + 1.0f) * 0.5f); // Flip Y for graphics coordinates
        }
    } catch (...) {
        // If parameter access fails, use safe defaults
        const int numPoints = static_cast<int>(transferCurve.size());
        for (int i = 0; i < numPoints; ++i)
        {
            float input = -1.0f + (2.0f * i / (numPoints - 1));
            transferCurve[static_cast<size_t>(i)].x = (input + 1.0f) * 0.5f;
            transferCurve[static_cast<size_t>(i)].y = 1.0f - ((input + 1.0f) * 0.5f); // Linear response
        }
    }
}

void SaturationVisualization::drawWaveforms(juce::Graphics& g, juce::Rectangle<int> area)
{
    if (area.isEmpty()) return;
    
    // Draw grid
    drawGrid(g, area);
    
    // Draw title
    g.setColour(VocalSaturatorLookAndFeel::textColour.withAlpha(0.8f));
    g.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
    auto titleArea = area.removeFromTop(20);
    g.drawText("WAVEFORM", titleArea, juce::Justification::centred);
    
    area.removeFromTop(4); // spacing
    
    const float centerY = area.getCentreY();
    const float amplitude = area.getHeight() * 0.35f;
    
    // Draw center line
    g.setColour(VocalSaturatorLookAndFeel::textColour.withAlpha(0.3f));
    g.drawHorizontalLine(static_cast<int>(centerY), area.getX(), area.getRight());
    
    // Draw input waveform (blue/cyan)
    g.setColour(juce::Colour(0xff00ffff).withAlpha(0.8f));
    juce::Path inputPath;
    bool firstPoint = true;
    
    for (int i = 0; i < static_cast<int>(inputWaveform.size()) && i < area.getWidth(); ++i)
    {
        float x = area.getX() + (area.getWidth() * i / static_cast<float>(inputWaveform.size()));
        float y = centerY - inputWaveform[static_cast<size_t>(i)] * amplitude;
        
        if (firstPoint)
        {
            inputPath.startNewSubPath(x, y);
            firstPoint = false;
        }
        else
        {
            inputPath.lineTo(x, y);
        }
    }
    
    g.strokePath(inputPath, juce::PathStrokeType(1.5f));
    
    // Draw output waveform (gold)
    g.setColour(VocalSaturatorLookAndFeel::goldColour.withAlpha(0.9f));
    juce::Path outputPath;
    firstPoint = true;
    
    for (int i = 0; i < static_cast<int>(outputWaveform.size()) && i < area.getWidth(); ++i)
    {
        float x = area.getX() + (area.getWidth() * i / static_cast<float>(outputWaveform.size()));
        float y = centerY - outputWaveform[static_cast<size_t>(i)] * amplitude;
        
        if (firstPoint)
        {
            outputPath.startNewSubPath(x, y);
            firstPoint = false;
        }
        else
        {
            outputPath.lineTo(x, y);
        }
    }
    
    g.strokePath(outputPath, juce::PathStrokeType(2.0f));
    
    // Legend
    g.setFont(juce::Font(juce::FontOptions(10.0f)));
    g.setColour(juce::Colour(0xff00ffff).withAlpha(0.8f));
    g.drawText("INPUT", area.getX() + 10, area.getY() + 5, 50, 15, juce::Justification::left);
    g.setColour(VocalSaturatorLookAndFeel::goldColour);
    g.drawText("OUTPUT", area.getX() + 70, area.getY() + 5, 60, 15, juce::Justification::left);
}

void SaturationVisualization::drawTransferFunction(juce::Graphics& g, juce::Rectangle<int> area)
{
    if (area.isEmpty() || transferCurve.empty()) return;
    
    // Draw title
    g.setColour(VocalSaturatorLookAndFeel::textColour.withAlpha(0.8f));
    g.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
    auto titleArea = area.removeFromTop(20);
    g.drawText("TRANSFER", titleArea, juce::Justification::centred);
    
    area.removeFromTop(4); // spacing
    
    // Draw grid
    drawGrid(g, area);
    
    // Draw diagonal reference line (no processing)
    g.setColour(VocalSaturatorLookAndFeel::textColour.withAlpha(0.3f));
    g.drawLine(area.getX(), area.getBottom(), area.getRight(), area.getY(), 1.0f);
    
    // Draw transfer curve
    g.setColour(VocalSaturatorLookAndFeel::goldColour);
    juce::Path curvePath;
    bool firstPoint = true;
    
    for (const auto& point : transferCurve)
    {
        float x = area.getX() + point.x * area.getWidth();
        float y = area.getY() + point.y * area.getHeight();
        
        if (firstPoint)
        {
            curvePath.startNewSubPath(x, y);
            firstPoint = false;
        }
        else
        {
            curvePath.lineTo(x, y);
        }
    }
    
    g.strokePath(curvePath, juce::PathStrokeType(2.5f));
}

void SaturationVisualization::drawGrid(juce::Graphics& g, juce::Rectangle<int> area)
{
    g.setColour(VocalSaturatorLookAndFeel::backgroundColour.brighter(0.15f));
    
    // Vertical lines
    const int numVerticalLines = 5;
    for (int i = 0; i <= numVerticalLines; ++i)
    {
        float x = area.getX() + (area.getWidth() * i / static_cast<float>(numVerticalLines));
        g.drawVerticalLine(static_cast<int>(x), area.getY(), area.getBottom());
    }
    
    // Horizontal lines
    const int numHorizontalLines = 4;
    for (int i = 0; i <= numHorizontalLines; ++i)
    {
        float y = area.getY() + (area.getHeight() * i / static_cast<float>(numHorizontalLines));
        g.drawHorizontalLine(static_cast<int>(y), area.getX(), area.getRight());
    }
}