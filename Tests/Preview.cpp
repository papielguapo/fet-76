#include "PluginProcessor.h"
#include <juce_gui_basics/juce_gui_basics.h>
#include <iostream>
int main(int argc,char** argv){juce::ScopedJuceInitialiser_GUI gui;FetProcessor p;p.prepareToPlay(48000,256);p.reduction.store(6);p.inputMeter.store(-15);p.outputMeter.store(-18);
    if(argc>3){auto* a=p.state.getParameter("model");a->setValueNotifyingHost(a->convertTo0to1(static_cast<float>(juce::String(argv[3]).getIntValue())));}
    if(argc>4&&juce::String(argv[4]).getIntValue()!=0)p.pressRatio(0,true);
    std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditor());if(argc>2){const int width=juce::String(argv[2]).getIntValue();editor->setSize(width,juce::roundToInt(width*248.0/960.0));}
    juce::File file(argc>1?juce::String(argv[1]):juce::String("preview.png"));juce::FileOutputStream stream(file);if(!stream.openedOk())return 1;stream.setPosition(0);stream.truncate();juce::PNGImageFormat png;if(!png.writeImageToStream(editor->createComponentSnapshot(editor->getLocalBounds(),true,1),stream))return 2;std::cout<<file.getFullPathName()<<'\n';return 0;}
