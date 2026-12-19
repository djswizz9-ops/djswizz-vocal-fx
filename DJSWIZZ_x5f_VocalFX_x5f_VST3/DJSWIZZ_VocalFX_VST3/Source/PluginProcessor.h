
#pragma once
#include <JuceHeader.h>
class DjswizzVocalFXAudioProcessor : public juce::AudioProcessor {
public:
    DjswizzVocalFXAudioProcessor();
    ~DjswizzVocalFXAudioProcessor() override;
    void prepareToPlay(double, int) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "DJSWIZZ Vocal FX"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    juce::AudioProcessorValueTreeState apvts { *this, nullptr, "Params", {
        std::make_unique<juce::AudioParameterFloat>("MIX", "Mix", 0.0f, 1.0f, 0.55f),
        std::make_unique<juce::AudioParameterFloat>("TIME", "Time", 0.05f, 3.0f, 1.2f),
        std::make_unique<juce::AudioParameterFloat>("FEEDBACK", "Feedback", 0.0f, 0.85f, 0.35f),
        std::make_unique<juce::AudioParameterFloat>("DAMPING", "Damping", 0.0f, 1.0f, 0.4f),
        std::make_unique<juce::AudioParameterFloat>("STEREO", "Stereo", 0.0f, 1.0f, 0.7f),
        std::make_unique<juce::AudioParameterChoice>("MODE", "Mode", juce::StringArray{"Clean","Echo","Shimmer","Dark"}, 2),
    }};
private:
    juce::dsp::Reverb reverb;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> delay { 44100 * 3 };
    juce::dsp::Chorus<float> chorus;
    float lastLevelL=0, lastLevelR=0;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DjswizzVocalFXAudioProcessor)
};
