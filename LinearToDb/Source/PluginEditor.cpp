/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

//==============================================================================
LinearToDbAudioProcessorEditor::LinearToDbAudioProcessorEditor (LinearToDbAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    
    linearSlider.setRange(0.001, 4.0, 0.0001);
    linearSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    linearSlider.setValue(0.001);
    linearSlider.setTextValueSuffix(" linear");
    linearSlider.setTextBoxStyle(juce::Slider::TextBoxAbove, false, 90, 25);
    
    addAndMakeVisible(linearSlider);
    
    dbLabel.setText("-60.00 dB", juce::dontSendNotification);
    dbLabel.setJustificationType(juce::Justification::centred);
    
    addAndMakeVisible(dbLabel);
    
    linearSlider.onValueChange = [this] ()
    {
        double linear = linearSlider.getValue();
        double db = 20 * std::log10(linear);
        DBG(db);
        
        dbLabel.setText(juce::String(db, 2) + " dB", juce::dontSendNotification);
    };
    
    setSize (400, 300);
}

LinearToDbAudioProcessorEditor::~LinearToDbAudioProcessorEditor()
{
}

//==============================================================================
void LinearToDbAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));
}

void LinearToDbAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    
    linearSlider.setBounds(125, 50, 150, 150);
    dbLabel.setBounds(125, 210, 150, 30);
}
