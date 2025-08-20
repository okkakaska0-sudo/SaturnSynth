/*
==============================================================================
PluginProcessor.h
VocalSaturator Pro - Main audio processor header

Professional vocal saturation plugin with 8 algorithms and oversampling
==============================================================================
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <juce_core/juce_core.h>
#include "Parameters.h"
#include "DSP/SaturationProcessor.h"

//==============================================================================
class VocalSaturatorProAudioProcessor : public juce::AudioProcessor,
                                        public juce::AudioProcessorValueTreeState::Listener
{
public:
    //==============================================================================
    VocalSaturatorProAudioProcessor();
    ~VocalSaturatorProAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================
    juce::AudioProcessorValueTreeState& getValueTreeState() { return valueTreeState; }
    
    // Parameter listener
    void parameterChanged(const juce::String& parameterID, float newValue) override;
    
    // Get current parameter values for UI
    float getCurrentInputLevel() const { return currentInputLevel.load(); }
    float getCurrentOutputLevel() const { return currentOutputLevel.load(); }
    
    // For visualization component
    juce::AudioBuffer<float>& getVisualizationBuffer() { return visualizationBuffer; }
    bool isVisualizationBufferReady() const { return visualizationBufferReady.load(); }
    void setVisualizationBufferReady(bool ready) { visualizationBufferReady.store(ready); }
    
    // Get current parameters for visualization
    float getCurrentDrive() const { return currentDrive.load(); }
    int getCurrentMode() const { return currentMode.load(); }
    float getCurrentTone() const { return currentTone.load(); }
    
private:
    //==============================================================================
    juce::AudioProcessorValueTreeState valueTreeState;
    
    // Oversampling
    struct OversamplingProcessor {
        std::unique_ptr<juce::dsp::Oversampling<float>> oversampler2x;
        std::unique_ptr<juce::dsp::Oversampling<float>> oversampler4x;
        std::unique_ptr<juce::dsp::Oversampling<float>> oversampler8x;
        
        void prepare(const juce::dsp::ProcessSpec& spec);
        void reset();
    };
    
    OversamplingProcessor oversamplingProcessor;
    
    // Filters
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> highCutFilter;
    
    // Level tracking for VU meters
    std::atomic<float> currentInputLevel { 0.0f };
    std::atomic<float> currentOutputLevel { 0.0f };
    
    // Visualization buffer
    juce::AudioBuffer<float> visualizationBuffer;
    std::atomic<bool> visualizationBufferReady { false };
    
    // Parameter smoothing
    juce::SmoothedValue<float> driveSmoothed;
    juce::SmoothedValue<float> toneSmoothed;
    juce::SmoothedValue<float> outputSmoothed;
    juce::SmoothedValue<float> mixSmoothed;
    juce::SmoothedValue<float> highCutSmoothed;
    
    // Current parameter values
    std::atomic<float> currentDrive { 2.3f };
    std::atomic<float> currentTone { -0.8f };
    std::atomic<float> currentOutput { 0.0f };
    std::atomic<float> currentMix { 100.0f };
    std::atomic<int> currentMode { 0 };
    std::atomic<bool> currentBypass { false };
    std::atomic<int> currentOversampling { 1 }; // 0=Off, 1=2x, 2=4x, 3=8x
    std::atomic<float> currentHighCut { 12000.0f };
    
    // Helper methods
    void updateParameters();
    void updateHighCutFilter();
    float calculateRMSLevel(const float* channelData, int numSamples);
    
    // Audio processing methods
    void processOversampledBlock(juce::dsp::AudioBlock<float>& block);
    void processChannel(float* channelData, int numSamples);
    void updateVisualizationBuffer(const juce::AudioBuffer<float>& inputBuffer);
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VocalSaturatorProAudioProcessor)
};
