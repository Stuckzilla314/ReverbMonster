#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
ReverbMonsterAudioProcessor::ReverbMonsterAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
#endif
    apvts(*this, nullptr, "Parameters", createParameterLayout())
{
    // Initialize reverb parameters for deep, lush reverb
    reverbParams.roomSize = 0.5f;
    reverbParams.damping = 0.5f;
    reverbParams.wetLevel = 0.0f;
    reverbParams.dryLevel = 1.0f;
    reverbParams.width = 1.0f;
    reverbParams.freezeMode = 0.0f;
}

ReverbMonsterAudioProcessor::~ReverbMonsterAudioProcessor()
{
}

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout ReverbMonsterAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // Reverb Depth Parameter (0-100%)
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "depth",
        "Reverb Depth",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f),
        0.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value, 1) + "%"; }
    ));

    // Room Size Parameter
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "roomsize",
        "Room Size",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f),
        75.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value, 1) + "%"; }
    ));

    // Damping Parameter
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "damping",
        "Damping",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f),
        30.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value, 1) + "%"; }
    ));

    // Width Parameter (stereo spread)
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "width",
        "Width",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f),
        100.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value, 1) + "%"; }
    ));

    // Distortion Parameter
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "distortion",
        "Distortion",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f),
        0.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float value, int) { return juce::String(value, 1) + "%"; }
    ));

    return layout;
}

//==============================================================================
const juce::String ReverbMonsterAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool ReverbMonsterAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool ReverbMonsterAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool ReverbMonsterAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double ReverbMonsterAudioProcessor::getTailLengthSeconds() const
{
    return 4.0; // Long tail for deep reverb
}

int ReverbMonsterAudioProcessor::getNumPrograms()
{
    return 1;
}

int ReverbMonsterAudioProcessor::getCurrentProgram()
{
    return 0;
}

void ReverbMonsterAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String ReverbMonsterAudioProcessor::getProgramName (int index)
{
    return {};
}

void ReverbMonsterAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void ReverbMonsterAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = getTotalNumOutputChannels();

    reverb.prepare(spec);
    updateReverbParameters();
}

void ReverbMonsterAudioProcessor::releaseResources()
{
    reverb.reset();
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool ReverbMonsterAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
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

void ReverbMonsterAudioProcessor::updateReverbParameters()
{
    // Get parameter values (0-100 range)
    float depth = apvts.getRawParameterValue("depth")->load();
    float roomSize = apvts.getRawParameterValue("roomsize")->load();
    float damping = apvts.getRawParameterValue("damping")->load();
    float width = apvts.getRawParameterValue("width")->load();

    // Convert to reverb parameter range (0.0-1.0)
    reverbParams.wetLevel = depth / 100.0f;
    reverbParams.dryLevel = 1.0f - (depth / 200.0f); // Keep some dry signal
    reverbParams.roomSize = roomSize / 100.0f;
    reverbParams.damping = damping / 100.0f;
    reverbParams.width = width / 100.0f;

    reverb.setParameters(reverbParams);
}

void ReverbMonsterAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear any extra output channels
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Get distortion amount for processing
    float distortionAmount = apvts.getRawParameterValue("distortion")->load() / 100.0f;

    // Update reverb parameters
    updateReverbParameters();

    // Process audio through distortion first (if enabled), then reverb
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    
    // Apply distortion with drive
    if (distortionAmount > 0.01f)
    {
        float drive = 1.0f + (distortionAmount * 20.0f);
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        {
            auto* channelData = buffer.getWritePointer(channel);
            for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
            {
                float driven = channelData[sample] * drive;
                channelData[sample] = std::tanh(driven * 2.0f) * 0.7f;
            }
        }
    }
    
    reverb.process(context);
}

//==============================================================================
bool ReverbMonsterAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* ReverbMonsterAudioProcessor::createEditor()
{
    return new ReverbMonsterAudioProcessorEditor (*this);
}

//==============================================================================
void ReverbMonsterAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void ReverbMonsterAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(apvts.state.getType()))
            apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ReverbMonsterAudioProcessor();
}
