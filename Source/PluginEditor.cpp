#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
ReverbMonsterAudioProcessorEditor::ReverbMonsterAudioProcessorEditor (ReverbMonsterAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Set up the main DEPTH dial (large rotary knob)
    depthSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    depthSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    depthSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::darkgreen);
    depthSlider.setColour(juce::Slider::thumbColourId, juce::Colours::lime);
    addAndMakeVisible(depthSlider);
    
    depthLabel.setText("DEPTH", juce::dontSendNotification);
    depthLabel.setFont(juce::Font(24.0f, juce::Font::bold));
    depthLabel.setJustificationType(juce::Justification::centred);
    depthLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(depthLabel);
    
    depthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getValueTreeState(), "depth", depthSlider);

    // Room Size Slider
    roomSizeSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    roomSizeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    roomSizeSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::darkblue);
    addAndMakeVisible(roomSizeSlider);
    
    roomSizeLabel.setText("Room Size", juce::dontSendNotification);
    roomSizeLabel.setJustificationType(juce::Justification::centred);
    roomSizeLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(roomSizeLabel);
    
    roomSizeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getValueTreeState(), "roomsize", roomSizeSlider);

    // Damping Slider
    dampingSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    dampingSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    dampingSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::darkred);
    addAndMakeVisible(dampingSlider);
    
    dampingLabel.setText("Damping", juce::dontSendNotification);
    dampingLabel.setJustificationType(juce::Justification::centred);
    dampingLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(dampingLabel);
    
    dampingAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getValueTreeState(), "damping", dampingSlider);

    // Width Slider
    widthSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    widthSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    widthSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::purple);
    addAndMakeVisible(widthSlider);
    
    widthLabel.setText("Width", juce::dontSendNotification);
    widthLabel.setJustificationType(juce::Justification::centred);
    widthLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(widthLabel);
    
    widthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getValueTreeState(), "width", widthSlider);

    // Distortion Slider (chunky!)
    distortionSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    distortionSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    distortionSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::orangered);
    distortionSlider.setColour(juce::Slider::thumbColourId, juce::Colours::orange);
    addAndMakeVisible(distortionSlider);
    
    distortionLabel.setText("DISTORTION", juce::dontSendNotification);
    distortionLabel.setFont(juce::Font(20.0f, juce::Font::bold));
    distortionLabel.setJustificationType(juce::Justification::centred);
    distortionLabel.setColour(juce::Label::textColourId, juce::Colours::orange);
    addAndMakeVisible(distortionLabel);
    
    distortionAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getValueTreeState(), "distortion", distortionSlider);

    setSize (700, 400);
}

ReverbMonsterAudioProcessorEditor::~ReverbMonsterAudioProcessorEditor()
{
}

//==============================================================================
void ReverbMonsterAudioProcessorEditor::paint (juce::Graphics& g)
{
    // Dark gradient background
    g.fillAll(juce::Colour(0xff1a1a1a));
    
    juce::ColourGradient gradient(
        juce::Colour(0xff0a0a0a), 0, 0,
        juce::Colour(0xff2a2a2a), getWidth(), getHeight(),
        false);
    g.setGradientFill(gradient);
    g.fillRect(getLocalBounds());

    // Title
    g.setColour(juce::Colours::lime);
    g.setFont(juce::Font(36.0f, juce::Font::bold));
    g.drawText("REVERB MONSTER", getLocalBounds().removeFromTop(60),
               juce::Justification::centred, true);

    // Subtitle
    g.setColour(juce::Colours::lightgreen);
    g.setFont(juce::Font(14.0f));
    g.drawText("Deep Reverb Processor", 0, 50, getWidth(), 30,
               juce::Justification::centred, true);

    // Draw frame around depth control
    g.setColour(juce::Colours::lime.withAlpha(0.3f));
    g.drawRoundedRectangle(50, 100, 220, 200, 10.0f, 2.0f);
    
    // Draw frame around distortion control
    g.setColour(juce::Colours::orangered.withAlpha(0.3f));
    g.drawRoundedRectangle(getWidth() - 270, 100, 220, 200, 10.0f, 2.0f);
}

void ReverbMonsterAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();
    bounds.removeFromTop(80); // Space for title
    
    // Top row: Main controls (Depth and Distortion)
    auto topRow = bounds.removeFromTop(200);
    
    // Left side - DEPTH control (large, left)
    auto depthArea = topRow.removeFromLeft(getWidth() / 2);
    depthLabel.setBounds(depthArea.removeFromTop(30).reduced(10));
    depthSlider.setBounds(depthArea.reduced(50));
    
    // Right side - DISTORTION control (large, right)
    auto distortionArea = topRow;
    distortionLabel.setBounds(distortionArea.removeFromTop(30).reduced(10));
    distortionSlider.setBounds(distortionArea.reduced(50));

    // Bottom row of secondary controls
    auto bottomArea = bounds.removeFromBottom(140);
    int numControls = 3;
    int controlWidth = bottomArea.getWidth() / numControls;
    
    // Room Size
    auto roomArea = bottomArea.removeFromLeft(controlWidth).reduced(10);
    roomSizeLabel.setBounds(roomArea.removeFromTop(20));
    roomSizeSlider.setBounds(roomArea);
    
    // Damping
    auto dampingArea = bottomArea.removeFromLeft(controlWidth).reduced(10);
    dampingLabel.setBounds(dampingArea.removeFromTop(20));
    dampingSlider.setBounds(dampingArea);
    
    // Width
    auto widthArea = bottomArea.reduced(10);
    widthLabel.setBounds(widthArea.removeFromTop(20));
    widthSlider.setBounds(widthArea);
}
