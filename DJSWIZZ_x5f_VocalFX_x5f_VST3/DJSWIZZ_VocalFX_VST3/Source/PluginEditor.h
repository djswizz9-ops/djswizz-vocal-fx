#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
class DjswizzEditor : public juce::AudioProcessorEditor {
public:
    DjswizzEditor(DjswizzVocalFXAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    DjswizzVocalFXAudioProcessor& p;
    juce::Image bg;
    juce::Slider mixKnob, timeKnob, fbKnob, dampKnob, stereoKnob;
    juce::ComboBox modeBox;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> a1,a2,a3,a4,a5;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> a6;
};
