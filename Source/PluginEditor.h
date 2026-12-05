#pragma once
#include "PluginProcessor.h"
class RackLook final : public juce::LookAndFeel_V4 {
public:
    bool grey=false;
    void drawRotarySlider(juce::Graphics&,int,int,int,int,float,float,float,juce::Slider&) override;
    void drawButtonBackground(juce::Graphics&,juce::Button&,const juce::Colour&,bool,bool) override;
    void drawButtonText(juce::Graphics&,juce::TextButton&,bool,bool) override;
};
class FetEditor final : public juce::AudioProcessorEditor,private juce::Timer {
public:
    explicit FetEditor(FetProcessor&);
    ~FetEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    void timerCallback() override;
    void choice(const char*,int);
    FetProcessor& processor;
    RackLook look;
    juce::Component canvas;
    std::array<juce::Slider,7> knobs;
    std::array<juce::Label,7> labels;
    std::array<juce::TextButton,4> ratios;
    std::array<juce::TextButton,3> meters;
    std::array<juce::TextButton,2> skins;
    juce::TextButton power {"POWER"},compOff {"COMP OFF"},external {"EXT SC"};
    juce::ComboBox model;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAttachments;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> modelAttachment;
    juce::TooltipWindow tips {this,650};
    float needle=0;
    int lastTheme=-1;
};
