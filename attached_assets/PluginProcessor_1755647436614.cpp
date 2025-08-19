/*
==============================================================================
PluginProcessor.cpp
VocalSaturator Pro - Main audio processor implementation

Professional vocal saturation plugin with 8 algorithms and oversampling
==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Parameters.h"

//==============================================================================
VocalSaturatorProAudioProcessor::VocalSaturatorProAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
       valueTreeState(*this, nullptr, "Parameters", createParameterLayout())
#else
     : valueTreeState(*this, nullptr, "Parameters", createParameterLayout())
#endif
{
    // Initialize atomic values from parameters
    currentDrive.store(2.3f);
    currentTone.store(-0.8f);
    currentOutput.store(0.0f);
    currentMix.store(100.0f);
    currentMode.store(0);
    currentBypass.store(false);
    currentOversampling.store(1);
    currentHighCut.store(12000.0f);
    
    // Initialize levels
    currentInputLevel.store(0.0f);
    currentOutputLevel.store(0.0f);
    
    // Add parameter listeners
    valueTreeState.addParameterListener(ParameterIDs::drive, this);
    valueTreeState.addParameterListener(ParameterIDs::tone, this);
    valueTreeState.addParameterListener(ParameterIDs::output, this);
    valueTreeState.addParameterListener(ParameterIDs::mix, this);
    valueTreeState.addParameterListener(ParameterIDs::mode, this);
    valueTreeState.addParameterListener(ParameterIDs::bypass, this);
    valueTreeState.addParameterListener(ParameterIDs::oversampling, this);
    valueTreeState.addParameterListener(ParameterIDs::highCut, this);
}

VocalSaturatorProAudioProcessor::~VocalSaturatorProAudioProcessor()
{
    // Remove parameter listeners
    valueTreeState.removeParameterListener(ParameterIDs::drive, this);
    valueTreeState.removeParameterListener(ParameterIDs::tone, this);
    valueTreeState.removeParameterListener(ParameterIDs::output, this);
    valueTreeState.removeParameterListener(ParameterIDs::mix, this);
    valueTreeState.removeParameterListener(ParameterIDs::mode, this);
    valueTreeState.removeParameterListener(ParameterIDs::bypass, this);
    valueTreeState.removeParameterListener(ParameterIDs::oversampling, this);
    valueTreeState.removeParameterListener(ParameterIDs::highCut, this);
}

//==============================================================================
const juce::String VocalSaturatorProAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool VocalSaturatorProAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool VocalSaturatorProAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool VocalSaturatorProAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double VocalSaturatorProAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int VocalSaturatorProAudioProcessor::getNumPrograms()
{
    return 1;
}

int VocalSaturatorProAudioProcessor::getCurrentProgram()
{
    return 0;
}

void VocalSaturatorProAudioProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused(index);
}

const juce::String VocalSaturatorProAudioProcessor::getProgramName (int index)
{
    juce::ignoreUnused(index);
    return {};
}

void VocalSaturatorProAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

//==============================================================================
void VocalSaturatorProAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Initialize DSP spec
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = static_cast<juce::uint32>(getTotalNumOutputChannels());
    
    // Prepare oversampling
    oversamplingProcessor.prepare(spec);
    
    // Prepare high cut filter
    highCutFilter.prepare(spec);
    updateHighCutFilter();
    
    // Setup parameter smoothing (100ms ramp time)
    const double rampTime = 0.1;
    driveSmoothed.reset(sampleRate, rampTime);
    toneSmoothed.reset(sampleRate, rampTime);
    outputSmoothed.reset(sampleRate, rampTime);
    mixSmoothed.reset(sampleRate, rampTime);
    highCutSmoothed.reset(sampleRate, rampTime);
    
    // Initialize visualization buffer
    visualizationBuffer.setSize(2, 512); // Stereo, 512 samples for visualization
    visualizationBuffer.clear();
    visualizationBufferReady.store(false);
    
    // Initialize current levels
    currentInputLevel.store(0.0f);
    currentOutputLevel.store(0.0f);
    
    // Initialize smoothed values with current parameters
    driveSmoothed.setCurrentAndTargetValue(currentDrive.load());
    toneSmoothed.setCurrentAndTargetValue(currentTone.load());
    outputSmoothed.setCurrentAndTargetValue(currentOutput.load());
    mixSmoothed.setCurrentAndTargetValue(currentMix.load());
    highCutSmoothed.setCurrentAndTargetValue(currentHighCut.load());
}

void VocalSaturatorProAudioProcessor::releaseResources()
{
    oversamplingProcessor.reset();
    highCutFilter.reset();
}

void VocalSaturatorProAudioProcessor::OversamplingProcessor::prepare(const juce::dsp::ProcessSpec& spec)
{
    oversampler2x = std::make_unique<juce::dsp::Oversampling<float>>(spec.numChannels, 1,
                                                                     juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR);
    oversampler4x = std::make_unique<juce::dsp::Oversampling<float>>(spec.numChannels, 2,
                                                                     juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR);
    oversampler8x = std::make_unique<juce::dsp::Oversampling<float>>(spec.numChannels, 3,
                                                                     juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR);
    
    oversampler2x->initProcessing(spec.maximumBlockSize);
    oversampler4x->initProcessing(spec.maximumBlockSize);
    oversampler8x->initProcessing(spec.maximumBlockSize);
}

void VocalSaturatorProAudioProcessor::OversamplingProcessor::reset()
{
    if (oversampler2x) oversampler2x->reset();
    if (oversampler4x) oversampler4x->reset();
    if (oversampler8x) oversampler8x->reset();
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool VocalSaturatorProAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
    #endif

    return true;
  #endif
}
#endif

void VocalSaturatorProAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear unused output channels
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Early return if bypassed (but still update meters)
    if (currentBypass.load())
    {
        // Still calculate levels for VU meters
        float inputLevel = 0.0f;
        for (int channel = 0; channel < numChannels; ++channel)
        {
            inputLevel = juce::jmax(inputLevel, calculateRMSLevel(buffer.getReadPointer(channel), numSamples));
        }
        currentInputLevel.store(inputLevel);
        currentOutputLevel.store(inputLevel); // Same as input when bypassed
        return;
    }
        
    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();
    
    // Update smoothed parameters
    updateParameters();
    
    // Calculate input level for VU meter
    float inputLevel = 0.0f;
    for (int channel = 0; channel < numChannels; ++channel)
    {
        inputLevel = juce::jmax(inputLevel, calculateRMSLevel(buffer.getReadPointer(channel), numSamples));
    }
    currentInputLevel.store(inputLevel);
    
    // Update visualization buffer with input
    updateVisualizationBuffer(buffer);
    
    // Create dry buffer for mix
    juce::AudioBuffer<float> dryBuffer;
    dryBuffer.makeCopyOf(buffer);
    
    // Process with or without oversampling
    const int oversamplingMode = currentOversampling.load();
    
    if (oversamplingMode > 0) // Oversampling enabled
    {
        juce::dsp::AudioBlock<float> block(buffer);
        
        // Select appropriate oversampler
        juce::dsp::Oversampling<float>* oversampler = nullptr;
        switch (oversamplingMode)
        {
            case 1: oversampler = oversamplingProcessor.oversampler2x.get(); break;
            case 2: oversampler = oversamplingProcessor.oversampler4x.get(); break;
            case 3: oversampler = oversamplingProcessor.oversampler8x.get(); break;
            default: break;
        }
        
        if (oversampler != nullptr)
        {
            // Upsample
            auto oversampledBlock = oversampler->processSamplesUp(block);
            
            // Process oversampled audio
            processOversampledBlock(oversampledBlock);
            
            // Downsample
            oversampler->processSamplesDown(block);
        }
    }
    else // No oversampling
    {
        // Process at original sample rate
        for (int channel = 0; channel < numChannels; ++channel)
        {
            auto* channelData = buffer.getWritePointer(channel);
            processChannel(channelData, numSamples);
        }
    }
    
    // Apply high cut filter
    juce::dsp::AudioBlock<float> filterBlock(buffer);
    highCutFilter.process(juce::dsp::ProcessContextReplacing<float>(filterBlock));
    
    // Apply mix
    const float mixAmount = mixSmoothed.getCurrentValue() / 100.0f;
    if (mixAmount < 1.0f)
    {
        for (int channel = 0; channel < numChannels; ++channel)
        {
            auto* wetData = buffer.getWritePointer(channel);
            const auto* dryData = dryBuffer.getReadPointer(channel);
            
            for (int sample = 0; sample < numSamples; ++sample)
            {
                wetData[sample] = dryData[sample] * (1.0f - mixAmount) + wetData[sample] * mixAmount;
            }
        }
    }
    
    // Apply output gain
    const float outputGain = juce::Decibels::decibelsToGain(outputSmoothed.getCurrentValue());
    buffer.applyGain(outputGain);
    
    // Calculate output level for VU meter
    float outputLevel = 0.0f;
    for (int channel = 0; channel < numChannels; ++channel)
    {
        outputLevel = juce::jmax(outputLevel, calculateRMSLevel(buffer.getReadPointer(channel), numSamples));
    }
    currentOutputLevel.store(outputLevel);
}

void VocalSaturatorProAudioProcessor::processOversampledBlock(juce::dsp::AudioBlock<float>& block)
{
    const int numChannels = static_cast<int>(block.getNumChannels());
    const int numSamples = static_cast<int>(block.getNumSamples());
    
    for (int channel = 0; channel < numChannels; ++channel)
    {
        auto* channelData = block.getChannelPointer(channel);
        processChannel(channelData, numSamples);
    }
}

void VocalSaturatorProAudioProcessor::processChannel(float* channelData, int numSamples)
{
    const auto mode = static_cast<SaturationMode>(currentMode.load());
    
    for (int sample = 0; sample < numSamples; ++sample)
    {
        // Get next smoothed values
        const float currentDriveValue = driveSmoothed.getNextValue();
        const float currentToneValue = toneSmoothed.getNextValue();
        
        float inputSample = channelData[sample];
        
        // Apply saturation
        float saturatedSample = SaturationProcessor::processSample(inputSample, currentDriveValue, mode);
        
        // Apply tone control
        saturatedSample = SaturationProcessor::applyToneControl(saturatedSample, currentToneValue);
        
        channelData[sample] = saturatedSample;
    }
}

void VocalSaturatorProAudioProcessor::updateVisualizationBuffer(const juce::AudioBuffer<float>& inputBuffer)
{
    if (inputBuffer.getNumChannels() == 0 || inputBuffer.getNumSamples() == 0)
        return;
        
    const int numSamples = juce::jmin(512, inputBuffer.getNumSamples());
    const int numChannels = juce::jmin(2, inputBuffer.getNumChannels());
    
    // Ensure visualization buffer is properly sized
    if (visualizationBuffer.getNumChannels() < numChannels || visualizationBuffer.getNumSamples() < numSamples)
        visualizationBuffer.setSize(numChannels, 512, false, false, true);
    
    // Copy input data to visualization buffer
    for (int channel = 0; channel < numChannels; ++channel)
    {
        if (channel < visualizationBuffer.getNumChannels())
        {
            visualizationBuffer.copyFrom(channel, 0, inputBuffer, channel, 0, numSamples);
            
            // Apply current processing to visualization buffer
            float* channelData = visualizationBuffer.getWritePointer(channel);
            if (channelData != nullptr)
            {
                const float drive = currentDrive.load();
                const float tone = currentTone.load();
                const auto mode = static_cast<SaturationMode>(currentMode.load());
                
                for (int sample = 0; sample < numSamples; ++sample)
                {
                    float inputSample = channelData[sample];
                    float saturatedSample = SaturationProcessor::processSample(inputSample, drive, mode);
                    saturatedSample = SaturationProcessor::applyToneControl(saturatedSample, tone);
                    channelData[sample] = saturatedSample;
                }
            }
        }
    }
    
    visualizationBufferReady.store(true);
}

//==============================================================================
bool VocalSaturatorProAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* VocalSaturatorProAudioProcessor::createEditor()
{
    return new VocalSaturatorProAudioProcessorEditor (*this);
}

//==============================================================================
void VocalSaturatorProAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = valueTreeState.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void VocalSaturatorProAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));

    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName (valueTreeState.state.getType()))
            valueTreeState.replaceState (juce::ValueTree::fromXml (*xmlState));
}

void VocalSaturatorProAudioProcessor::parameterChanged(const juce::String& parameterID, float newValue)
{
    if (parameterID == ParameterIDs::drive)
    {
        currentDrive.store(newValue);
        driveSmoothed.setTargetValue(newValue);
    }
    else if (parameterID == ParameterIDs::tone)
    {
        currentTone.store(newValue);
        toneSmoothed.setTargetValue(newValue);
    }
    else if (parameterID == ParameterIDs::output)
    {
        currentOutput.store(newValue);
        outputSmoothed.setTargetValue(newValue);
    }
    else if (parameterID == ParameterIDs::mix)
    {
        currentMix.store(newValue);
        mixSmoothed.setTargetValue(newValue);
    }
    else if (parameterID == ParameterIDs::mode)
    {
        currentMode.store(static_cast<int>(newValue));
    }
    else if (parameterID == ParameterIDs::bypass)
    {
        currentBypass.store(newValue > 0.5f);
    }
    else if (parameterID == ParameterIDs::oversampling)
    {
        currentOversampling.store(static_cast<int>(newValue));
    }
    else if (parameterID == ParameterIDs::highCut)
    {
        currentHighCut.store(newValue);
        highCutSmoothed.setTargetValue(newValue);
        updateHighCutFilter();
    }
}

void VocalSaturatorProAudioProcessor::updateParameters()
{
    // This is called in processBlock to ensure smooth parameter updates
    // The smoothed values are automatically interpolated
}

void VocalSaturatorProAudioProcessor::updateHighCutFilter()
{
    if (getSampleRate() <= 0.0) return; // Safety check
    
    const float cutoffFreq = highCutSmoothed.getCurrentValue();
    const float nyquist = static_cast<float>(getSampleRate()) * 0.5f;
    const float safeCutoff = juce::jlimit(20.0f, nyquist * 0.95f, cutoffFreq);
    
    auto coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(getSampleRate(), safeCutoff);
    *highCutFilter.state = *coefficients;
}

float VocalSaturatorProAudioProcessor::calculateRMSLevel(const float* channelData, int numSamples)
{
    if (channelData == nullptr || numSamples <= 0)
        return 0.0f;
        
    float sum = 0.0f;
    for (int i = 0; i < numSamples; ++i)
    {
        const float sample = channelData[i];
        sum += sample * sample;
    }
    return std::sqrt(sum / static_cast<float>(numSamples));
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new VocalSaturatorProAudioProcessor();
}
