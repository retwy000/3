#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class IndieToneAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit IndieToneAudioProcessorEditor (IndieToneAudioProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    IndieToneAudioProcessor& audioProcessor;
    juce::ComboBox presetBox;
    juce::Label titleLabel, subtitleLabel;
    juce::Slider driveSlider, toneSlider, levelSlider, mixSlider;
    juce::Label driveLabel, toneLabel, levelLabel, mixLabel;
    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Attachment> driveAttachment, toneAttachment, levelAttachment, mixAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (IndieToneAudioProcessorEditor)
};
