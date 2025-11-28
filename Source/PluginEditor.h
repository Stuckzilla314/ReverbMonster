#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

//==============================================================================
/**
    Reverb Monster GUI Editor
*/
class ReverbMonsterAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    ReverbMonsterAudioProcessorEditor (ReverbMonsterAudioProcessor&);
    ~ReverbMonsterAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    ReverbMonsterAudioProcessor& audioProcessor;

    // Main reverb depth slider (rotary dial)
    juce::Slider depthSlider;
    juce::Label depthLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> depthAttachment;

    // Additional controls
    juce::Slider roomSizeSlider;
    juce::Label roomSizeLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> roomSizeAttachment;

    juce::Slider dampingSlider;
    juce::Label dampingLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> dampingAttachment;

    juce::Slider widthSlider;
    juce::Label widthLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> widthAttachment;

    juce::Slider distortionSlider;
    juce::Label distortionLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> distortionAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ReverbMonsterAudioProcessorEditor)
};
