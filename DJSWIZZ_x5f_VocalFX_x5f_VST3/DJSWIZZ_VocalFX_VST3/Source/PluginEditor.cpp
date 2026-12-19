
#include "PluginEditor.h"
#include "BinaryData.h"
DjswizzEditor::DjswizzEditor(DjswizzVocalFXAudioProcessor& proc) : AudioProcessorEditor(&proc), p(proc){
    setSize(560, 780);
    bg = juce::ImageCache::getFromMemory(BinaryData::DJSWIZZ_Design_jpg, BinaryData::DJSWIZZ_Design_jpgSize);
    // Knobs invisibles par-dessus le design exact - on ne modifie pas le visuel
    auto setup = [&](juce::Slider& s){ s.setSliderStyle(juce::Slider::RotaryVerticalDrag); s.setTextBoxStyle(juce::Slider::NoTextBox,false,0,0); s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::transparentBlack); s.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colours::transparentBlack); s.setColour(juce::Slider::thumbColourId, juce::Colours::transparentBlack); addAndMakeVisible(s); };
    setup(mixKnob); setup(timeKnob); setup(fbKnob); setup(dampKnob); setup(stereoKnob);
    modeBox.addItemList({"Clean","Echo","Shimmer","Dark"},1); modeBox.setOpaque(false); addAndMakeVisible(modeBox);
    a1=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.apvts,"MIX",mixKnob);
    a2=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.apvts,"TIME",timeKnob);
    a3=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.apvts,"FEEDBACK",fbKnob);
    a4=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.apvts,"DAMPING",dampKnob);
    a5=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.apvts,"STEREO",stereoKnob);
    a6=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.apvts,"MODE",modeBox);
}
void DjswizzEditor::paint(juce::Graphics& g){ if(bg.isValid()) g.drawImageWithin(bg,0,0,getWidth(),getHeight(),juce::RectanglePlacement::stretchToFit); else g.fillAll(juce::Colours::black); }
void DjswizzEditor::resized(){
    // Positions calquees sur TON design, sans le changer
    mixKnob.setBounds(180,180,200,200); // Pyramide = MIX
    modeBox.setBounds(180,470,200,35); // Boutons modes
    timeKnob.setBounds(70,600,80,80); fbKnob.setBounds(180,600,80,80); dampKnob.setBounds(290,600,80,80); stereoKnob.setBounds(400,600,80,80);
}
