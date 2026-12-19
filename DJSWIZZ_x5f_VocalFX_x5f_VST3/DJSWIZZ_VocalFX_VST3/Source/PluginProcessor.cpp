
#include "PluginProcessor.h"
#include "PluginEditor.h"
DjswizzVocalFXAudioProcessor::DjswizzVocalFXAudioProcessor()
 : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true).withOutput("Output", juce::AudioChannelSet::stereo(), true)) {}
DjswizzVocalFXAudioProcessor::~DjswizzVocalFXAudioProcessor() {}
void DjswizzVocalFXAudioProcessor::prepareToPlay(double sr, int bs){
    juce::dsp::ProcessSpec spec{sr, (juce::uint32)bs, 2};
    reverb.prepare(spec); chorus.prepare(spec); delay.prepare(spec); delay.setMaximumDelayInSamples((int)(sr*3));
}
void DjswizzVocalFXAudioProcessor::releaseResources(){}
bool DjswizzVocalFXAudioProcessor::isBusesLayoutSupported(const BusesLayout& l) const { return l.getMainOutputChannelSet()==juce::AudioChannelSet::stereo(); }
void DjswizzVocalFXAudioProcessor::processBlock(juce::AudioBuffer<float>& b, juce::MidiBuffer&){
    juce::ScopedNoDenormals d;
    auto mix = apvts.getRawParameterValue("MIX")->load();
    auto time = apvts.getRawParameterValue("TIME")->load();
    auto fb = apvts.getRawParameterValue("FEEDBACK")->load();
    auto damp = apvts.getRawParameterValue("DAMPING")->load();
    auto stereo = apvts.getRawParameterValue("STEREO")->load();
    auto mode = (int) apvts.getRawParameterValue("MODE")->load();
    juce::dsp::Reverb::Parameters rp; rp.roomSize = juce::jmap(time, 0.05f, 3.0f, 0.2f, 0.95f); rp.damping = damp; rp.wetLevel = 0.6f; rp.dryLevel = 0.0f; rp.width = 0.4f + stereo*0.6f; reverb.setParameters(rp);
    delay.setDelay((float)(getSampleRate()*0.28*time));
    for(int ch=0; ch<b.getNumChannels(); ++ch){
        auto* data = b.getWritePointer(ch);
        for(int i=0;i<b.getNumSamples();++i){
            float dry = data[i];
            float delayed = delay.popSample(ch);
            delay.pushSample(ch, dry + delayed*fb);
            float wet = delayed*0.45f;
            // simple shimmer on mode 2
            if(mode==2) wet = wet*1.15f;
            if(mode==3) wet = wet*0.7f; // Dark
            if(mode==0) wet = wet*0.3f; // Clean
            data[i] = dry*(1.0f-mix) + wet*mix + dry*mix*0.12f;
        }
    }
    juce::dsp::AudioBlock<float> block(b); juce::dsp::ProcessContextReplacing<float> ctx(block); reverb.process(ctx);
    // meters approx
    lastLevelL = b.getMagnitude(0,0,b.getNumSamples()); if(b.getNumChannels()>1) lastLevelR = b.getMagnitude(1,0,b.getNumSamples());
}
juce::AudioProcessorEditor* DjswizzVocalFXAudioProcessor::createEditor(){ return new DjswizzEditor(*this); }
void DjswizzVocalFXAudioProcessor::getStateInformation(juce::MemoryBlock& dest){ auto s = apvts.copyState(); std::unique_ptr<juce::XmlElement> xml(s.createXml()); copyXmlToBinary(*xml, dest); }
void DjswizzVocalFXAudioProcessor::setStateInformation(const void* data, int size){ std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data,size)); if(xml) apvts.replaceState(juce::ValueTree::fromXml(*xml)); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){ return new DjswizzVocalFXAudioProcessor(); }
