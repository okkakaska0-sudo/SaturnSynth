/*
==============================================================================
PluginEditor.cpp
VocalSaturator Pro - GUI Editor Implementation

Professional dark theme with gold accents, 720x480 size
==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
VocalSaturatorProAudioProcessorEditor::VocalSaturatorProAudioProcessorEditor (VocalSaturatorProAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Set look and feel
    setLookAndFeel(&lookAndFeel);
    
    // Set window size (720x480 - standard AU size)
    setSize(720, 480);
    setResizable(false, false);
    
    // Title label
    titleLabel.setText("VocalSaturator Pro", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(juce::FontOptions(28.0f, juce::Font::bold)));
    titleLabel.setJustificationType(juce::Justification::centred);
    titleLabel.setColour(juce::Label::textColourId, VocalSaturatorLookAndFeel::goldColour);
    addAndMakeVisible(titleLabel);
    
    // Create knobs
    driveKnob = std::make_unique<KnobComponent>(audioProcessor.getValueTreeState(), ParameterIDs::drive, "DRIVE");
    toneKnob = std::make_unique<KnobComponent>(audioProcessor.getValueTreeState(), ParameterIDs::tone, "TONE");
    outputKnob = std::make_unique<KnobComponent>(audioProcessor.getValueTreeState(), ParameterIDs::output, "OUTPUT");
    mixKnob = std::make_unique<KnobComponent>(audioProcessor.getValueTreeState(), ParameterIDs::mix, "MIX");
    highCutKnob = std::make_unique<KnobComponent>(audioProcessor.getValueTreeState(), ParameterIDs::highCut, "HIGH CUT");
    
    addAndMakeVisible(*driveKnob);
    addAndMakeVisible(*toneKnob);
    addAndMakeVisible(*outputKnob);
    addAndMakeVisible(*mixKnob);
    addAndMakeVisible(*highCutKnob);
    
    // Mode selector
    modeLabel.setText("MODE", juce::dontSendNotification);
    modeLabel.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
    modeLabel.setJustificationType(juce::Justification::centred);
    modeLabel.setColour(juce::Label::textColourId, VocalSaturatorLookAndFeel::textColour);
    addAndMakeVisible(modeLabel);
    
    modeComboBox.addItem("A - Punchy", 1);
    modeComboBox.addItem("N - Neutral", 2);
    modeComboBox.addItem("E - Even", 3);
    modeComboBox.addItem("T - Triode", 4);
    modeComboBox.addItem("P - Pentode", 5);
    modeComboBox.addItem("V - Vintage", 6);
    modeComboBox.addItem("VOCAL", 7);
    modeComboBox.addItem("HARMONIC", 8);
    modeComboBox.setSelectedId(1);
    addAndMakeVisible(modeComboBox);
    
    modeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.getValueTreeState(), ParameterIDs::mode, modeComboBox);
    
    // Oversampling selector
    oversamplingLabel.setText("QUALITY", juce::dontSendNotification);
    oversamplingLabel.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
    oversamplingLabel.setJustificationType(juce::Justification::centred);
    oversamplingLabel.setColour(juce::Label::textColourId, VocalSaturatorLookAndFeel::textColour);
    addAndMakeVisible(oversamplingLabel);
    
    oversamplingComboBox.addItem("Standard", 1);
    oversamplingComboBox.addItem("High (2x)", 2);
    oversamplingComboBox.addItem("Ultra (4x)", 3);
    oversamplingComboBox.addItem("Extreme (8x)", 4);
    oversamplingComboBox.setSelectedId(2);
    addAndMakeVisible(oversamplingComboBox);
    
    oversamplingAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.getValueTreeState(), ParameterIDs::oversampling, oversamplingComboBox);
    
    // Bypass button
    bypassButton.setButtonText("BYPASS");
    bypassButton.setClickingTogglesState(true);
    addAndMakeVisible(bypassButton);
    
    bypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        audioProcessor.getValueTreeState(), ParameterIDs::bypass, bypassButton);
    
    // VU Meters
    inputMeter = std::make_unique<VUMeter>(VUMeter::Type::Input);
    outputMeter = std::make_unique<VUMeter>(VUMeter::Type::Output);
    addAndMakeVisible(*inputMeter);
    addAndMakeVisible(*outputMeter);
    
    inputMeterLabel.setText("IN", juce::dontSendNotification);
    inputMeterLabel.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
    inputMeterLabel.setJustificationType(juce::Justification::centred);
    inputMeterLabel.setColour(juce::Label::textColourId, VocalSaturatorLookAndFeel::textColour);
    addAndMakeVisible(inputMeterLabel);
    
    outputMeterLabel.setText("OUT", juce::dontSendNotification);
    outputMeterLabel.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
    outputMeterLabel.setJustificationType(juce::Justification::centred);
    outputMeterLabel.setColour(juce::Label::textColourId, VocalSaturatorLookAndFeel::textColour);
    addAndMakeVisible(outputMeterLabel);
    
    // Saturation Visualization
    saturationVisualization = std::make_unique<SaturationVisualization>(audioProcessor);
    addAndMakeVisible(*saturationVisualization);
    
    // Start timer for VU meter updates (30 FPS)
    startTimer(33);
}

VocalSaturatorProAudioProcessorEditor::~VocalSaturatorProAudioProcessorEditor()
{
    stopTimer(); // Stop timer first
    
    // Safely cleanup components
    if (saturationVisualization)
        saturationVisualization.reset();
    if (inputMeter)
        inputMeter.reset();
    if (outputMeter)
        outputMeter.reset();
    if (driveKnob)
        driveKnob.reset();
    if (toneKnob)
        toneKnob.reset();
    if (outputKnob)
        outputKnob.reset();
    if (mixKnob)
        mixKnob.reset();
    if (highCutKnob)
        highCutKnob.reset();
    
    // Reset parameter attachments
    modeAttachment.reset();
    oversamplingAttachment.reset();
    bypassAttachment.reset();
    
    setLookAndFeel(nullptr);
}

//==============================================================================
void VocalSaturatorProAudioProcessorEditor::paint (juce::Graphics& g)
{
    drawBackground(g);
    drawLogo(g);
    drawModeDescription(g);
}

void VocalSaturatorProAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    
    // Header area (60px)
    auto headerArea = area.removeFromTop(60);
    titleLabel.setBounds(headerArea.reduced(20));
    
    // VU meters on the sides (with safety checks)
    auto meterArea = area.removeFromLeft(35);
    if (inputMeter)
        inputMeter->setBounds(meterArea.removeFromTop(250).reduced(6));
    inputMeterLabel.setBounds(meterArea.removeFromTop(15));
    
    meterArea = area.removeFromRight(35);
    if (outputMeter)
        outputMeter->setBounds(meterArea.removeFromTop(250).reduced(6));
    outputMeterLabel.setBounds(meterArea.removeFromTop(15));
    
    // Main controls area
    auto controlsArea = area.reduced(15);
    
    // Top row - main knobs (reduced height to make room for visualization)
    auto topRow = controlsArea.removeFromTop(120);
    auto knobWidth = topRow.getWidth() / 5;
    
    // Set knob bounds with safety checks
    if (driveKnob)
        driveKnob->setBounds(topRow.removeFromLeft(knobWidth).reduced(8));
    if (toneKnob) 
        toneKnob->setBounds(topRow.removeFromLeft(knobWidth).reduced(8));
    if (outputKnob)
        outputKnob->setBounds(topRow.removeFromLeft(knobWidth).reduced(8));
    if (mixKnob)
        mixKnob->setBounds(topRow.removeFromLeft(knobWidth).reduced(8));
    if (highCutKnob)
        highCutKnob->setBounds(topRow.removeFromLeft(knobWidth).reduced(8));
    
    controlsArea.removeFromTop(10); // Spacing
    
    // Visualization area (with safety check)
    auto visualizationArea = controlsArea.removeFromTop(120);
    if (saturationVisualization)
        saturationVisualization->setBounds(visualizationArea.reduced(10));
    
    controlsArea.removeFromTop(10); // Spacing
    
    // Middle row - mode and quality selectors
    auto middleRow = controlsArea.removeFromTop(70);
    auto selectorWidth = middleRow.getWidth() / 2;
    
    auto modeArea = middleRow.removeFromLeft(selectorWidth).reduced(15);
    modeLabel.setBounds(modeArea.removeFromTop(18));
    modeComboBox.setBounds(modeArea.removeFromTop(28));
    
    auto qualityArea = middleRow.reduced(15);
    oversamplingLabel.setBounds(qualityArea.removeFromTop(18));
    oversamplingComboBox.setBounds(qualityArea.removeFromTop(28));
    
    controlsArea.removeFromTop(10); // Spacing
    
    // Bottom row - bypass button
    auto bottomRow = controlsArea.removeFromTop(40);
    bypassButton.setBounds(bottomRow.withSizeKeepingCentre(90, 35));
}

void VocalSaturatorProAudioProcessorEditor::timerCallback()
{
    // Safety check to prevent crashes
    if (!isVisible())
        return;
        
    try {
        // Update VU meters with safety checks
        if (inputMeter && outputMeter)
        {
            const float inputLevel = audioProcessor.getCurrentInputLevel();
            const float outputLevel = audioProcessor.getCurrentOutputLevel();
            
            // Clamp levels to safe range
            const float safeInputLevel = juce::jlimit(0.0f, 2.0f, inputLevel);
            const float safeOutputLevel = juce::jlimit(0.0f, 2.0f, outputLevel);
            
            inputMeter->setLevel(safeInputLevel);
            outputMeter->setLevel(safeOutputLevel);
        }
    } catch (...) {
        // If something goes wrong, stop the timer to prevent further crashes
        stopTimer();
    }
}

void VocalSaturatorProAudioProcessorEditor::drawBackground(juce::Graphics& g)
{
    // Fill background
    g.fillAll(VocalSaturatorLookAndFeel::backgroundColour);
    
    // Draw gradient overlay
    juce::ColourGradient gradient(
        VocalSaturatorLookAndFeel::backgroundColour.brighter(0.1f), 0, 0,
        VocalSaturatorLookAndFeel::backgroundColour.darker(0.1f), 0, static_cast<float>(getHeight()),
        false);
    g.setGradientFill(gradient);
    g.fillAll();
    
    // Draw subtle grid pattern
    g.setColour(VocalSaturatorLookAndFeel::backgroundColour.brighter(0.02f));
    const int gridSize = 20;
    for (int x = 0; x < getWidth(); x += gridSize)
    {
        g.drawVerticalLine(x, 0.0f, static_cast<float>(getHeight()));
    }
    for (int y = 0; y < getHeight(); y += gridSize)
    {
        g.drawHorizontalLine(y, 0.0f, static_cast<float>(getWidth()));
    }
    
    // Draw border
    g.setColour(VocalSaturatorLookAndFeel::goldColour.withAlpha(0.3f));
    g.drawRect(getLocalBounds(), 2);
}

void VocalSaturatorProAudioProcessorEditor::drawLogo(juce::Graphics& g)
{
    // Draw company logo area
    auto logoArea = juce::Rectangle<int>(getWidth() - 150, 10, 140, 25);
    
    g.setColour(VocalSaturatorLookAndFeel::goldColour.withAlpha(0.7f));
    g.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::italic)));
    g.drawText("AudioDev Studio", logoArea, juce::Justification::centredRight, true);
}

void VocalSaturatorProAudioProcessorEditor::drawModeDescription(juce::Graphics& g)
{
    // Draw mode description at bottom
    auto descArea = juce::Rectangle<int>(20, getHeight() - 50, getWidth() - 40, 35);
    
    g.setColour(VocalSaturatorLookAndFeel::textColour.withAlpha(0.8f));
    g.setFont(juce::Font(juce::FontOptions(10.0f)));
    
    juce::String description = getCurrentModeDescription();
    g.drawText(description, descArea, juce::Justification::centred, true);
}

juce::String VocalSaturatorProAudioProcessorEditor::getCurrentModeDescription() const
{
    const int currentMode = static_cast<int>(modeComboBox.getSelectedId()) - 1;
    
    switch (currentMode)
    {
        case 0: return "A - Punchy: SSL console saturation with asymmetric clipping for punchy, aggressive sound";
        case 1: return "N - Neutral: Smooth tape saturation with balanced harmonic content";
        case 2: return "E - Even: Tube preamp simulation emphasizing even harmonics for warmth";
        case 3: return "T - Triode: Classic 12AX7 triode warmth with musical distortion";
        case 4: return "P - Pentode: Aggressive pentode harmonics with odd-order distortion";
        case 5: return "V - Vintage: Vintage console saturation with soft clipping characteristics";
        case 6: return "VOCAL: Specially optimized saturation for vocal processing with presence boost";
        case 7: return "HARMONIC: Advanced harmonic exciter with multiple harmonic frequencies";
        default: return "Professional vocal saturation with 8 different algorithms";
    }
}