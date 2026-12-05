#include "PluginProcessor.h"
#include "PluginEditor.h"
namespace {constexpr const char* ids[]={"input","output","attack","release","ratio","model","mix","trim","sc","compOff","bypass","ext","meter","skin"};}
FetProcessor::FetProcessor():AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true).withInput("Sidechain",juce::AudioChannelSet::stereo(),false)),state(*this,nullptr,"Fet76State",layout()){
    for(size_t i=0;i<params.size();++i)params[i]=state.getRawParameterValue(ids[i]);
}
juce::AudioProcessorValueTreeState::ParameterLayout FetProcessor::layout(){
    juce::AudioProcessorValueTreeState::ParameterLayout p;
    const auto f=[&](const char* id,const char* name,float lo,float hi,float step,float def){p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(id,1),name,juce::NormalisableRange<float>(lo,hi,step),def));};
    const auto c=[&](const char* id,const char* name,juce::StringArray items,int def){p.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(id,1),name,items,def));};
    const auto b=[&](const char* id,const char* name){p.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID(id,1),name,false));};
    const juce::NormalisableRange<float> attenuation(-60,0,
        [](float,float,float p){return p<=.25f?-60+96*p:-36+(p-.25f)*48;},
        [](float,float,float value){return value<=-36?(value+60)/96:.25f+(value+36)/48;},
        [](float,float,float value){return juce::jlimit(-60.0f,0.0f,std::round(value*10)*.1f);});
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("input",1),"Input attenuation (dB)",attenuation,-30));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("output",1),"Output attenuation (dB)",attenuation,-18));
    f("attack","Attack",1,7,.01f,3);f("release","Release",1,7,.01f,4);
    c("ratio","Ratio",{"4:1","8:1","12:1","20:1","All"},0);c("model","Model",{"Blacky","Bluey"},0);
    f("mix","Mix (%)",0,100,.1f,100);f("trim","Output trim (dB)",-18,18,.1f,0);f("sc","Detector HPF (Hz)",20,500,1,20);
    b("compOff","Compressor off");b("bypass","Bypass");b("ext","External sidechain");
    c("meter","Meter mode",{"Gain reduction","Input","Output"},0);c("skin","Panel finish (legacy)",{"Black","Grey"},0);return p;
}
bool FetProcessor::isBusesLayoutSupported(const BusesLayout& l)const{
    auto m=l.getMainInputChannelSet();if(m!=l.getMainOutputChannelSet()||(m!=juce::AudioChannelSet::mono()&&m!=juce::AudioChannelSet::stereo()))return false;
    if(l.inputBuses.size()>1){auto s=l.inputBuses[1];return s.isDisabled()||s==juce::AudioChannelSet::mono()||s==juce::AudioChannelSet::stereo();}return true;
}
void FetProcessor::prepareToPlay(double sr,int){dsp.prepare(sr);setLatencySamples(0);}
void FetProcessor::processBlock(juce::AudioBuffer<float>& buffer,juce::MidiBuffer&){
    juce::ScopedNoDenormals denormals;auto in=getBusBuffer(buffer,true,0);auto out=getBusBuffer(buffer,false,0);auto sc=getBusBuffer(buffer,true,1);
    fet76::Settings s;s.input=params[0]->load();s.output=params[1]->load();s.attack=params[2]->load();s.release=params[3]->load();s.ratio=juce::jlimit(0,4,juce::roundToInt(params[4]->load()));s.model=juce::jlimit(0,1,juce::roundToInt(params[5]->load()));s.mix=params[6]->load()*.01f;s.trim=params[7]->load();s.scHz=params[8]->load();s.compOff=params[9]->load()>.5f;s.bypass=params[10]->load()>.5f;dsp.set(s);
    const int n=buffer.getNumSamples(),channels=in.getNumChannels();const bool external=params[11]->load()>.5f&&sc.getNumChannels()>0;
    const float* l=in.getReadPointer(0);const float* r=in.getReadPointer(channels>1?1:0);const float* sl=external?sc.getReadPointer(0):nullptr;const float* sr=external?sc.getReadPointer(sc.getNumChannels()>1?1:0):nullptr;
    float* ol=out.getWritePointer(0);float* oright=channels>1?out.getWritePointer(1):nullptr;float inPeak=0,outPeak=0;
    for(int i=0;i<n;++i){const float a=l[i],b=r[i];const auto y=dsp.tick(a,b,external?sl[i]:a,external?sr[i]:b);ol[i]=y[0];if(oright)oright[i]=y[1];inPeak=juce::jmax(inPeak,std::abs(a),std::abs(b));outPeak=juce::jmax(outPeak,std::abs(y[0]),std::abs(y[1]));}
    reduction.store(dsp.gainReduction());const float decay=static_cast<float>(std::exp(-n/(.3*getSampleRate())));
    const auto meter=[decay](float value,std::atomic<float>& db){db.store(juce::Decibels::gainToDecibels(juce::jmax(value,juce::Decibels::decibelsToGain(db.load())*decay),-100.0f));};meter(inPeak,inputMeter);meter(outPeak,outputMeter);
}
void FetProcessor::getStateInformation(juce::MemoryBlock& b){auto v=state.copyState();v.setProperty("uiWidth",editorWidth.load(),nullptr);v.setProperty("previousRatio",previousRatio.load(),nullptr);if(auto x=v.createXml())copyXmlToBinary(*x,b);}
void FetProcessor::setStateInformation(const void* data,int n){if(auto x=getXmlFromBinary(data,n))if(x->hasTagName(state.state.getType())){editorWidth.store(juce::jlimit(320,1440,x->getIntAttribute("uiWidth",640)));previousRatio.store(juce::jlimit(0,3,x->getIntAttribute("previousRatio",0)));state.replaceState(juce::ValueTree::fromXml(*x));}}
void FetProcessor::pressRatio(int selected,bool controlDown){
    auto* a=state.getParameter("ratio");const int current=juce::roundToInt(state.getRawParameterValue("ratio")->load());int target=current;
    if(controlDown){if(current==4)target=juce::jlimit(0,3,previousRatio.load());else{previousRatio.store(juce::jlimit(0,3,current));target=4;}}
    else{if(current==4)return;target=juce::jlimit(0,3,selected);previousRatio.store(target);}
    a->beginChangeGesture();a->setValueNotifyingHost(a->convertTo0to1(static_cast<float>(target)));a->endChangeGesture();
}
juce::AudioProcessorEditor* FetProcessor::createEditor(){return new FetEditor(*this);}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new FetProcessor();}
