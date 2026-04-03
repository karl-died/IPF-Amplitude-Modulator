/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

typedef juce::AudioProcessorValueTreeState::SliderAttachment SliderAttachment;
typedef juce::AudioProcessorValueTreeState::ButtonAttachment ButtonAttachment;

using namespace juce;

//==============================================================================
/**
*/
class Ipf_amAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    Ipf_amAudioProcessorEditor (Ipf_amAudioProcessor&, AudioProcessorValueTreeState&);
    ~Ipf_amAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    Ipf_amAudioProcessor& audioProcessor;
    
    AudioProcessorValueTreeState& valueTreeState;
    
    struct LabeledSlider
    {
        std::string parameterName;
        std::string labelName;
        Label label{};
        Slider slider{};
        std::unique_ptr<SliderAttachment> attachment{};
        
        LabeledSlider(std::string pn, std::string ln) : parameterName(pn), labelName(ln) {}
        LabeledSlider() {}
        LabeledSlider& operator=(const LabeledSlider& other)
        {
            parameterName = other.parameterName;
            labelName = other.labelName;
            return *this;
        }
    };
    
    LabeledSlider gammaSlider  {"gamma", "γ"};
    LabeledSlider alphaSlider  {"alpha", "α"};
    LabeledSlider beta1Slider  {"beta1", "β1"};
    LabeledSlider beta2Slider  {"beta2", "β2"};
    LabeledSlider smoothSlider {"smoothing", "smooth"};
    LabeledSlider mixSlider    {"mix", "mix"};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Ipf_amAudioProcessorEditor)
};
