cmake_minimum_required(VERSION 3.22)
project(IndieTone VERSION 0.1.0)

# JUCE is expected as a sibling folder, or set JUCE_DIR to its CMake package.
add_subdirectory(JUCE)

juce_add_plugin(IndieTone
    COMPANY_NAME "IndieTone Audio"
    BUNDLE_ID "audio.indietone.plugin"
    PLUGIN_MANUFACTURER_CODE IdTa
    PLUGIN_CODE InT1
    FORMATS VST3 Standalone
    PRODUCT_NAME "IndieTone"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(IndieTone)

target_sources(IndieTone PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_compile_features(IndieTone PRIVATE cxx_std_17)
target_compile_definitions(IndieTone PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(IndieTone PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
