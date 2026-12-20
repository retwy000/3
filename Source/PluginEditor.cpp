#include "PluginEditor.h"

IndieToneAudioProcessorEditor::IndieToneAudioProcessorEditor (IndieToneAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (620, 390);
    titleLabel.setText ("INDIETONE", juce::dontSendNotification);
    titleLabel.setFont (juce::Font (juce::FontOptions (30.0f, juce::Font::bold)));
    titleLabel.setColour (juce::Label::textColourId, juce::Colour (0xfff2e7d5));
    addAndMakeVisible (titleLabel);

    subtitleLabel.setText ("GUITAR COLOUR LAB  /  V0.1", juce::dontSendNotification);
    subtitleLabel.setFont (juce::Font (juce::FontOptions (11.0f)));
    subtitleLabel.setColour (juce::Label::textColourId, juce::Colour (0xffc5b7a3));
    addAndMakeVisible (subtitleLabel);

    presetBox.addItem ("Clean Jangle", 1);
    presetBox.addItem ("Bedroom Warmth", 2);
    presetBox.addItem ("Fuzzy Sunset", 3);
    presetBox.addItem ("Glass Chorus Base", 4);
    presetBox.addItem ("Shoegaze Wall", 5);
    presetBox.addItem ("Bright DI", 6);
    presetBox.setSelectedId (2);
    presetBox.onChange = [this] { audioProcessor.loadPreset (presetBox.getSelectedId() - 1); };
    addAndMakeVisible (presetBox);

    auto setup = [this] (juce::Slider& s, juce::Label& l, const juce::String& name)
    {
        s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 74, 20);
        s.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffd69a58));
        s.setColour (juce::Slider::thumbColourId, juce::Colour (0xffffd6a0));
        s.setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xfff2e7d5));
        s.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff302a27));
        l.setText (name, juce::dontSendNotification);
        l.setJustificationType (juce::Justification::centred);
        l.setColour (juce::Label::textColourId, juce::Colour (0xffe6d5bd));
        addAndMakeVisible (s); addAndMakeVisible (l);
    };
    setup (driveSlider, driveLabel, "DRIVE");
    setup (toneSlider, toneLabel, "TONE");
    setup (levelSlider, levelLabel, "OUTPUT");
    setup (mixSlider, mixLabel, "MIX");

    auto& state = audioProcessor.parameters;
    driveAttachment = std::make_unique<Attachment> (state, "drive", driveSlider);
    toneAttachment  = std::make_unique<Attachment> (state, "tone", toneSlider);
    levelAttachment = std::make_unique<Attachment> (state, "level", levelSlider);
    mixAttachment   = std::make_unique<Attachment> (state, "mix", mixSlider);
}

void IndieToneAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff211e1c));
    g.setColour (juce::Colour (0xff39312b));
    g.fillRoundedRectangle (18.0f, 18.0f, 584.0f, 354.0f, 18.0f);
    g.setColour (juce::Colour (0xffd69a58));
    g.fillRoundedRectangle (28.0f, 28.0f, 4.0f, 334.0f, 2.0f);
    g.setColour (juce::Colour (0xff77624d));
    g.drawHorizontalLine (100, 48.0f, 570.0f);
    g.setColour (juce::Colour (0xffbba58c));
    g.setFont (12.0f);
    g.drawText ("ORIGINAL ANALOG-INSPIRED GUITAR PROCESSOR", 48, 337, 520, 20, juce::Justification::centred);
}

void IndieToneAudioProcessorEditor::resized()
{
    titleLabel.setBounds (48, 38, 250, 42);
    subtitleLabel.setBounds (50, 76, 250, 18);
    presetBox.setBounds (365, 53, 190, 30);
    juce::Slider* sliders[] = { &driveSlider, &toneSlider, &levelSlider, &mixSlider };
    juce::Label* labels[] = { &driveLabel, &toneLabel, &levelLabel, &mixLabel };
    for (int i = 0; i < 4; ++i)
    {
        const int x = 48 + i * 133;
        labels[i]->setBounds (x, 135, 112, 22);
        sliders[i]->setBounds (x, 155, 112, 145);
    }
}
