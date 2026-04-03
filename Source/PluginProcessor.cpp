/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
Ipf_amAudioProcessor::Ipf_amAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
parameters(*this, nullptr, Identifier("ipf_am"),
           {
    std::make_unique<AudioParameterFloat> (ParameterID {"gamma", 1 },
                                           "gamma",
                                           NormalisableRange<float>(0.f, 1.0f, 0.001f, 1.0f),
                                           0.5f),
    std::make_unique<AudioParameterFloat> (ParameterID {"alpha", 1 },
                                           "alpha",
                                           NormalisableRange<float>(0.f, 1.0f, 0.001f, 1.0f),
                                           0.5f),
    std::make_unique<AudioParameterFloat> (ParameterID {"beta1", 1 },
                                           "beta1",
                                           NormalisableRange<float>(0.f, 1.0f, 0.001f, 1.0f),
                                           0.2f),
    std::make_unique<AudioParameterFloat> (ParameterID {"beta2", 1 },
                                           "beta2",
                                           NormalisableRange<float>(0.f, 1.0f, 0.001f, 1.0f),
                                           0.1f),
    std::make_unique<AudioParameterFloat> (ParameterID {"smoothing", 1 },
                                           "smoothing",
                                           NormalisableRange<float>(200.f, 5000.0f, 1.0f, 0.5f),
                                           20000.f),
    std::make_unique<AudioParameterFloat> (ParameterID {"mix", 1 },
                                           "mix",
                                           NormalisableRange<float>(0.f, 1.0f, 0.001f, 1.0f),
                                           1.0f)

})
#endif
{
    gamma = parameters.getRawParameterValue("gamma");
    alpha = parameters.getRawParameterValue("alpha");
    beta1 = parameters.getRawParameterValue("beta1");
    beta2 = parameters.getRawParameterValue("beta2");
    smoothingParam = parameters.getRawParameterValue("smoothing");
    mixParam = parameters.getRawParameterValue("mix");
    
    prevSmoothing = smoothingParam->load();
    prevMix = mixParam->load();
    
    for(int i = 0; i < 2; i++)
    {
        diracify.emplace_back();
        diracify[i].setMode(Diracify::ONE_WAY);
        ipf.emplace_back();
        smoothing.emplace_back(smoothingParam->load(), 0.5f, StateVariableFilter::LOWPASS);
        amp.push_back(1.f);
    }
}

Ipf_amAudioProcessor::~Ipf_amAudioProcessor()
{
}

//==============================================================================
const juce::String Ipf_amAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool Ipf_amAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool Ipf_amAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool Ipf_amAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double Ipf_amAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int Ipf_amAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int Ipf_amAudioProcessor::getCurrentProgram()
{
    return 0;
}

void Ipf_amAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String Ipf_amAudioProcessor::getProgramName (int index)
{
    return {};
}

void Ipf_amAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void Ipf_amAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    for(int i = 0; i < 2; i++)
        smoothing[i].setSampleRate(sampleRate);
}

void Ipf_amAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool Ipf_amAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void Ipf_amAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
    
    float mix = mixParam->load();
    float s = smoothingParam->load();
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        ipf[channel].setCoefficients({alpha->load(), beta1->load(), beta2->load()});
        auto* channelData = buffer.getWritePointer (channel);
        for(int sample = 0; sample < buffer.getNumSamples(); sample++)
        {
            float d = diracify[channel].process(channelData[sample]);
            
            if(d > 0)
                amp[channel] = ipf[channel].getNext(d, gamma->load());
            
            float g = ((float) sample / buffer.getNumSamples());
            smoothing[channel].setFrequency(prevSmoothing + (s - prevSmoothing) * g);
            float mod = channelData[sample] * smoothing[channel].process(amp[channel]);
            float m = prevMix + (mix - prevMix) * g;
            channelData[sample] = m * mod + (1.f - m) * channelData[sample];
        }
    }
    prevSmoothing = s;
    prevMix = mix;
}

//==============================================================================
bool Ipf_amAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* Ipf_amAudioProcessor::createEditor()
{
    return new Ipf_amAudioProcessorEditor (*this, parameters);
}

//==============================================================================
void Ipf_amAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void Ipf_amAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));

    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName (parameters.state.getType()))
            parameters.replaceState (ValueTree::fromXml (*xmlState));
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Ipf_amAudioProcessor();
}
