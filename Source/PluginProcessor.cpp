#include "PluginProcessor.h"
#include "PluginEditor.h"

IndieToneAudioProcessor::IndieToneAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout IndieToneAudioProcessor::createParameterLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    p.push_back (std::make_unique<AudioParameterFloat> ("drive", "Drive", NormalisableRange<float> (0.0f, 10.0f, 0.01f), 3.0f));
    p.push_back (std::make_unique<AudioParameterFloat> ("tone", "Tone", NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.58f));
    p.push_back (std::make_unique<AudioParameterFloat> ("level", "Level", NormalisableRange<float> (-24.0f, 12.0f, 0.01f), -3.0f));
    p.push_back (std::make_unique<AudioParameterFloat> ("mix", "Mix", NormalisableRange<float> (0.0f, 1.0f, 0.001f), 1.0f));
    return { p.begin(), p.end() };
}

void IndieToneAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    dry.setSize (1, juce::jmax (samplesPerBlock, 512));
    juce::dsp::ProcessSpec spec { sampleRate, 512, (juce::uint32) getTotalNumOutputChannels() };
    for (auto& f : toneFilters) f.prepare (spec);
    auto cutoff = juce::jmap (parameters.getRawParameterValue("tone")->load(), 0.0f, 1.0f, 900.0f, 12000.0f);
    toneCoefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass (sampleRate, cutoff);
    for (auto& f : toneFilters) f.coefficients = toneCoefficients;
}

void IndieToneAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = juce::jmin (buffer.getNumChannels(), 2);
    const float drive = parameters.getRawParameterValue("drive")->load();
    const float tone = parameters.getRawParameterValue("tone")->load();
    const float outputDb = parameters.getRawParameterValue("level")->load();
    const float mix = parameters.getRawParameterValue("mix")->load();
    const float preGain = 1.0f + drive * 1.65f;
    const float outGain = juce::Decibels::decibelsToGain (outputDb);
    auto cutoff = juce::jmap (tone, 0.0f, 1.0f, 900.0f, 12000.0f);
    toneCoefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass (currentSampleRate, cutoff);
    for (auto& f : toneFilters) f.coefficients = toneCoefficients;

    for (int ch = 0; ch < channels; ++ch)
    {
        auto* data = buffer.getWritePointer(ch);
        dry.setSize (1, buffer.getNumSamples(), false, false, true);
        dry.copyFrom (0, 0, data, buffer.getNumSamples());

        for (int n = 0; n < buffer.getNumSamples(); ++n)
        {
            const float x = data[n] * preGain;
            // Smooth, bounded saturation with a little asymmetry for harmonic colour.
            const float saturated = std::tanh (x + 0.08f * x * x) / std::tanh (1.0f + 0.08f);
            data[n] = saturated;
        }

        juce::dsp::AudioBlock<float> block (buffer);
        auto channelBlock = block.getSingleChannelBlock ((size_t) ch);
        juce::dsp::ProcessContextReplacing<float> context (channelBlock);
        toneFilters[ch].process (context);

        for (int n = 0; n < buffer.getNumSamples(); ++n)
        {
            const float wet = data[n] * outGain;
            data[n] = (dry.getSample (0, n) * (1.0f - mix) + wet * mix);
            data[n] = juce::jlimit (-1.0f, 1.0f, data[n]);
        }
    }
}

void IndieToneAudioProcessor::loadPreset (int index)
{
    struct Preset { float drive, tone, level, mix; };
    static constexpr Preset presets[] = {
        { 1.2f, 0.72f, -1.0f, 1.0f }, // Clean Jangle
        { 2.8f, 0.62f, -3.0f, 1.0f }, // Bedroom Warmth
        { 5.2f, 0.50f, -6.0f, 1.0f }, // Fuzzy Sunset
        { 3.6f, 0.83f, -4.0f, 1.0f }, // Glass Chorus Base
        { 6.8f, 0.38f, -8.0f, 1.0f }, // Shoegaze Wall
        { 0.7f, 0.90f,  0.0f, 1.0f }  // Bright DI
    };
    const auto i = juce::jlimit (0, 5, index);
    parameters.getParameterAsValue("drive") = presets[i].drive;
    parameters.getParameterAsValue("tone")  = presets[i].tone;
    parameters.getParameterAsValue("level") = presets[i].level;
    parameters.getParameterAsValue("mix")   = presets[i].mix;
}

juce::AudioProcessorEditor* IndieToneAudioProcessor::createEditor()
{
    return new IndieToneAudioProcessorEditor (*this);
}

bool IndieToneAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& in  = layouts.getMainInputChannelSet();
    const auto& out = layouts.getMainOutputChannelSet();
    return in == out && (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo());
}

void IndieToneAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void IndieToneAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new IndieToneAudioProcessor();
}
