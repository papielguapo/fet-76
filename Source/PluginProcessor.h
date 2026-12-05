#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "FetCompressor.h"
#include <atomic>
class FetProcessor final : public juce::AudioProcessor {
public:
    FetProcessor();
    const juce::String getName() const override { return "FET 76"; }
    void prepareToPlay(double,int) override;
    void releaseResources() override {}
    void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    bool hasEditor() const override {return true;}
    juce::AudioProcessorEditor* createEditor() override;
    double getTailLengthSeconds() const override {return 0;}
    bool acceptsMidi() const override {return false;}
    bool producesMidi() const override {return false;}
    int getNumPrograms() override {return 1;}
    int getCurrentProgram() override {return 0;}
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override {return {};}
    void changeProgramName(int,const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*,int) override;
    void pressRatio(int selected,bool controlDown);
    juce::AudioProcessorValueTreeState state;
    std::atomic<int> editorWidth {640};
    std::atomic<int> previousRatio {0};
    std::atomic<float> reduction {0},inputMeter {-100},outputMeter {-100};
private:
    static juce::AudioProcessorValueTreeState::ParameterLayout layout();
    fet76::Compressor dsp;
    std::array<std::atomic<float>*,14> params {};
};
