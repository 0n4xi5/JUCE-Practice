/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

//==============================================================================
DbToLinearAudioProcessorEditor::DbToLinearAudioProcessorEditor (DbToLinearAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    
    dbSlider.setRange(-60.0, 12.0, 0.01);
    dbSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    dbSlider.setTextValueSuffix(" dB");
    dbSlider.setValue(0.0);
    dbSlider.setTextBoxStyle(juce::Slider::TextBoxAbove, false, 90, 25);
    
    addAndMakeVisible(dbSlider);
    
    linearLabel.setText("1.000000", juce::dontSendNotification);
    linearLabel.setJustificationType(juce::Justification::centred);
    
    addAndMakeVisible(linearLabel);
    
    dbSlider.onValueChange = [this] ()
    {
        double db = dbSlider.getValue();
        double linear = std::pow(10.0, db/20.0);
        
        linearLabel.setText(juce::String(linear, 6), juce::dontSendNotification);
    };
    
    setSize (400, 300);
}

DbToLinearAudioProcessorEditor::~DbToLinearAudioProcessorEditor()
{
}

//==============================================================================
void DbToLinearAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));
}

void DbToLinearAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    
    dbSlider.setBounds(125, 50, 150, 150);
    linearLabel.setBounds(125, 210, 150, 30);
}
