/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
Ipf_amAudioProcessorEditor::Ipf_amAudioProcessorEditor (Ipf_amAudioProcessor& p, AudioProcessorValueTreeState& vts)
: AudioProcessorEditor (&p), audioProcessor (p), valueTreeState(vts)
{
    auto addSlider = [this] (LabeledSlider& slider, String suffix, int x, int y, int w, int h)
    {
        slider.label.setText(slider.labelName, dontSendNotification);
        slider.label.setJustificationType(Justification::centred);
        slider.label.setBounds(x, y, w, 50);
        addAndMakeVisible(slider.label);
        
        slider.slider.setBounds(x, y + 35, w, h - 40);
        slider.slider.setSliderStyle(Slider::SliderStyle::RotaryHorizontalVerticalDrag);
        slider.slider.setTextBoxStyle(Slider::TextEntryBoxPosition::TextBoxBelow,
                                      false,
                                      100,
                                      15);
        slider.slider.setTextValueSuffix(suffix);
        addAndMakeVisible(slider.slider);
        slider.attachment.reset(new SliderAttachment(this->valueTreeState,
                                                     slider.parameterName,
                                                     slider.slider));
        slider.slider.onValueChange = [this] () {
            this->repaint();
        };
    };
    
    int w1 = 140;
    int h1 = 145;
    
    addSlider(gammaSlider,  "",   0, 0, w1, h1);
    addSlider(alphaSlider,  "", 120, 0, w1, h1);
    addSlider(beta1Slider,  "", 240, 0, w1, h1);
    addSlider(beta2Slider,  "", 360, 0, w1, h1);
    addSlider(smoothSlider, "", 480, 0, w1, h1);
    addSlider(mixSlider,    "", 600, 0, w1, h1);

    setSize (740, 170);
}

Ipf_amAudioProcessorEditor::~Ipf_amAudioProcessorEditor()
{
}

//==============================================================================
void Ipf_amAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
}

void Ipf_amAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
}
