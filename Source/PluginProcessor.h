/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "Diracify.h"
#include "IPF.h"
#include "StateVariableFilter.h"

using namespace juce;
//==============================================================================
/**
*/
class Ipf_amAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    Ipf_amAudioProcessor();
    ~Ipf_amAudioProcessor() override;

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

private:
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Ipf_amAudioProcessor)
    
    AudioProcessorValueTreeState parameters;
    
    std::vector<Diracify> diracify{};
    std::vector<IPF<2>> ipf{};
    std::vector<StateVariableFilter> smoothing;
    float smoothingCutoff = 20000.f;

    std::vector<float> amp;
    
    std::atomic<float>* gamma;
    std::atomic<float>* alpha;
    std::atomic<float>* beta1;
    std::atomic<float>* beta2;
    std::atomic<float>* smoothingParam;
    std::atomic<float>* mixParam;
    float prevSmoothing = 20000.f;
    float prevMix = 0.f;
};
