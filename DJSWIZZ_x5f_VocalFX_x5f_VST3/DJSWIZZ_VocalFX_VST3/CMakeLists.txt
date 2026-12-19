
cmake_minimum_required(VERSION 3.22)
project(DJSWIZZ_VocalFX VERSION 1.0.0)
add_subdirectory(JUCE)
juce_add_plugin(DJSWIZZ_VocalFX
  COMPANY_NAME "DJSWIZZ"
  PLUGIN_MANUFACTURER_CODE Djsw
  PLUGIN_CODE DjVx
  FORMATS VST3
  PRODUCT_NAME "DJSWIZZ Vocal FX"
  IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE IS_MIDI_EFFECT FALSE
  COPY_PLUGIN_AFTER_BUILD TRUE
)
juce_add_binary_data(DJSWIZZ_BinaryData SOURCES Source/DJSWIZZ_Design.jpg)
juce_generate_juce_header(DJSWIZZ_VocalFX)
target_sources(DJSWIZZ_VocalFX PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_compile_definitions(DJSWIZZ_VocalFX PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(DJSWIZZ_VocalFX PRIVATE DJSWIZZ_BinaryData juce::juce_audio_utils juce::juce_dsp)
