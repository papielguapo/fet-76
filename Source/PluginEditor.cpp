#include "PluginEditor.h"
#include "PersonalSignature.h"
#include <FetSkinData.h>
namespace {
constexpr float w=960,h=248,panelH=186;
juce::Font font(float size,bool bold=false){return juce::Font(juce::FontOptions(size,bold?juce::Font::bold:juce::Font::plain));}
const juce::Colour light(0xffe6e5e0),dark(0xff242526),amber(0xffe8c98c);
juce::Image softwareImage(const void* data,int bytes){
    auto decoded=juce::ImageFileFormat::loadFrom(data,static_cast<size_t>(bytes));
    juce::Image software(juce::Image::ARGB,decoded.getWidth(),decoded.getHeight(),true,juce::SoftwareImageType());
    juce::Graphics graphics(software);graphics.drawImageAt(decoded,0,0);return software;
}
const juce::Image& hardwareArtwork(){static const auto image=softwareImage(FetSkinData::HeatMetal_jpg,FetSkinData::HeatMetal_jpgSize);return image;}
const juce::Image& knobImage(){static const auto image=hardwareArtwork().getClippedImage({568,694,368,368});return image;}
const juce::Image& metalImage(){static const auto image=hardwareArtwork().getClippedImage({100,305,1300,70});return image;}
void drawBusMeter(juce::Graphics& g,float meterValue){
    juce::Graphics::ScopedSaveState saved(g);
    g.addTransform(juce::AffineTransform::translation(-92.0f,-68.0f).scaled(212.0f/235.0f,98.0f/118.0f).translated(567.0f,44.0f));
    const juce::Rectangle<float> window(92,68,235,118);
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xff16191a),92,68,juce::Colour(0xff51504a),210,186,false));g.fillRoundedRectangle(window,5);g.setColour(juce::Colour(0xff77756b));g.drawRoundedRectangle(window,5,1.3f);g.setColour(juce::Colours::black);g.drawRoundedRectangle(window.reduced(3),3,2);
    g.setColour(juce::Colours::white.withAlpha(.16f));g.drawLine(94,68,324,68,.65f);g.setColour(juce::Colours::black.withAlpha(.8f));g.drawLine(94,187,324,187,1.6f);
    const juce::Point<float> pivot(210,221);
    {juce::Graphics::ScopedSaveState clip(g);g.reduceClipRegion(window.toNearestInt().reduced(5));
        const auto point=[&](float a,float radius){return juce::Point<float>(pivot.x+std::sin(a)*radius,pivot.y-std::cos(a)*radius);};
        for(int i=0;i<=20;++i){const float a=-.88f+i/20.0f*1.76f;const auto a1=point(a,127),a2=point(a,i%4==0?113.0f:120.0f);g.setColour(juce::Colour(0xffe6e2ce).withAlpha(i%4==0?1.0f:.55f));g.drawLine({a1,a2},i%4==0?1.5f:.65f);if(i%4==0){auto t=point(a,140);t.x=juce::jlimit(109.0f,309.0f,t.x);g.setFont(font(12));g.drawText(juce::String(i),juce::roundToInt(t.x)-12,juce::roundToInt(t.y)-8,24,16,juce::Justification::centred);}}
        g.setColour(juce::Colour(0xffe6e2ce));g.setFont(font(14,true));g.drawText("dB",130,145,160,20,juce::Justification::centred);g.setFont(font(11,true));g.drawText("COMPRESSION",130,166,160,16,juce::Justification::centred);
        const float angle=-.88f+juce::jlimit(0.0f,20.0f,meterValue)/20*1.76f;const auto tip=point(angle,129);g.setColour(juce::Colours::black.withAlpha(.45f));g.drawLine({pivot.translated(1,2),tip.translated(1,2)},3);g.setColour(juce::Colour(0xfffff1d0));g.drawLine({pivot,tip},1.6f);
        g.setGradientFill(juce::ColourGradient(juce::Colours::white.withAlpha(.05f),100,75,juce::Colours::transparentWhite,180,185,false));g.fillRect(window);
        juce::Path reflection;reflection.startNewSubPath(96,72);reflection.lineTo(252,72);reflection.lineTo(176,179);reflection.lineTo(96,179);reflection.closeSubPath();
        g.setGradientFill(juce::ColourGradient(juce::Colours::white.withAlpha(.065f),100,73,juce::Colours::transparentWhite,192,178,false));g.fillPath(reflection);
    }
}
void screw(juce::Graphics& g,float x,float y){g.setColour(juce::Colours::black.withAlpha(.6f));g.fillEllipse(x-6,y-5,13,13);g.setGradientFill(juce::ColourGradient(juce::Colour(0xffa0a2a3),x-5,y-6,juce::Colour(0xff252729),x+5,y+6,false));g.fillEllipse(x-6,y-6,12,12);g.setColour(juce::Colour(0xff0a0b0c));g.drawLine(x-3,y+3,x+3,y-3,1.8f);}
}
void RackLook::drawRotarySlider(juce::Graphics& g,int x,int y,int width,int height,float p,float start,float end,juce::Slider& slider){
    const auto c=juce::Rectangle<float>(static_cast<float>(x),static_cast<float>(y),static_cast<float>(width),static_cast<float>(height)).getCentre();const float d=static_cast<float>(juce::jmin(width,height)),r=d*.35f,a=start+p*(end-start);
    g.setColour(juce::Colours::black.withAlpha(.25f));g.fillEllipse(c.x-r-5,c.y-r,2*r+10,2*r+10);
    g.setColour(juce::Colours::black.withAlpha(.75f));g.fillEllipse(c.x-r-1,c.y-r+2,2*r+2,2*r+2);
    const bool lower=static_cast<bool>(slider.getProperties().getWithDefault("lowerKnob",false));const auto accent=grey!=lower?juce::Colour(0xff42b4ff):juce::Colour(0xffffa239);
    juce::Path track;track.addCentredArc(c.x,c.y,r+5,r+5,0,start,end,true);g.setColour(accent.withAlpha(.14f));g.strokePath(track,juce::PathStrokeType(6));g.setColour(accent.withAlpha(.3f));g.strokePath(track,juce::PathStrokeType(2));
    const float origin=slider.getMinimum()<0&&slider.getMaximum()>0?(start+end)*.5f:start;juce::Path arc;arc.addCentredArc(c.x,c.y,r+5,r+5,0,juce::jmin(origin,a),juce::jmax(origin,a),true);g.setColour(accent);g.strokePath(arc,juce::PathStrokeType(2.6f,juce::PathStrokeType::curved,juce::PathStrokeType::rounded));
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xff9a9da0),c.x-r,c.y-r,juce::Colour(0xff101214),c.x+r,c.y+r,false));g.drawEllipse(c.x-r-1,c.y-r-1,2*r+2,2*r+2,1.2f);
    juce::Graphics::ScopedSaveState cap(g);
    g.addTransform(juce::AffineTransform::rotation(a-juce::MathConstants<float>::twoPi-juce::degreesToRadians(24.0f),c.x,c.y));
    juce::Path circle;circle.addEllipse(c.x-r,c.y-r,2*r,2*r);g.reduceClipRegion(circle);
    g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);g.drawImage(knobImage(),{c.x-r,c.y-r,2*r,2*r});
}
void RackLook::drawButtonBackground(juce::Graphics& g,juce::Button& b,const juce::Colour&,bool over,bool down){
    auto r=b.getLocalBounds().toFloat().reduced(.7f);bool on=b.getToggleState();g.setColour(juce::Colours::black.withAlpha(.7f));g.fillRoundedRectangle(r.translated(0,1.5f),2);
    g.setGradientFill(juce::ColourGradient(on?juce::Colour(0xffd0d0c9):juce::Colour(0xff56595b),r.getX(),r.getY(),on?juce::Colour(0xff838985):juce::Colour(0xff24272a),r.getX(),r.getBottom(),false));g.fillRoundedRectangle(r.translated(0,down?1.0f:0.0f),2);g.setColour(over?light:juce::Colour(0xff8a8c8a));g.drawRoundedRectangle(r,2,.8f);
    if(on){g.setColour(amber);g.fillRoundedRectangle(r.getX()+3,r.getY()+3,2,r.getHeight()-6,1);}
}
void RackLook::drawButtonText(juce::Graphics& g,juce::TextButton& b,bool,bool){g.setFont(font(10,true));g.setColour(b.getToggleState()?dark:light);g.drawText(b.getButtonText(),b.getLocalBounds().reduced(3),juce::Justification::centred);}
FetEditor::FetEditor(FetProcessor& p):AudioProcessorEditor(p),processor(p){
    const int initial=juce::jlimit(320,1440,p.editorWidth.load());setLookAndFeel(&look);addAndMakeVisible(canvas);
    look.setColour(juce::ComboBox::backgroundColourId,juce::Colour(0xff17191b));look.setColour(juce::ComboBox::textColourId,light);look.setColour(juce::ComboBox::outlineColourId,juce::Colour(0xff5d6264));
    look.setColour(juce::PopupMenu::backgroundColourId,juce::Colour(0xff17191b));look.setColour(juce::PopupMenu::textColourId,light);
    const char* ids[]={"input","output","attack","release","mix","trim","sc"};const char* titles[]={"INPUT","OUTPUT","ATTACK","RELEASE","MIX","TRIM","SC HPF"};const double defaults[]={-30,-18,4,4,100,0,20};
    for(size_t i=0;i<knobs.size();++i){auto& k=knobs[i];canvas.addAndMakeVisible(k);k.setName(titles[i]);k.getProperties().set("lowerKnob",i>=4);k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setRotaryParameters(juce::MathConstants<float>::pi*1.25f,juce::MathConstants<float>::pi*2.75f,true);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,i<4?70:60,i<4?18:16);k.setDoubleClickReturnValue(true,defaults[i]);k.setColour(juce::Slider::textBoxBackgroundColourId,juce::Colour(0xff161819));k.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);k.setColour(juce::Slider::textBoxTextColourId,light);
        sliderAttachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.state,ids[i],k));k.textFromValueFunction=[i](double v){if(i<2)return v<=-59.99?juce::String("-INF"):juce::String(v,1)+" dB";if(i==2||i==3)return juce::String(v,2);if(i==4)return juce::String(v,1)+" %";if(i==5)return juce::String(v,1)+" dB";return v<=20?juce::String("Off"):juce::String(v,0)+" Hz";};
        k.valueFromTextFunction=[i](const juce::String& text){if(i<2&&text.containsIgnoreCase("inf"))return -60.0;if(i==6&&text.containsIgnoreCase("off"))return 20.0;return text.getDoubleValue();};
        k.updateText();k.setTooltip(i==2||i==3?"1 = slowest; 7 = fastest. Shift for fine adjustment.":juce::String(titles[i])+". Double click resets; Shift for fine adjustment.");
        auto& l=labels[i];canvas.addAndMakeVisible(l);l.setText(titles[i],juce::dontSendNotification);l.setJustificationType(juce::Justification::centred);l.setFont(font(i<4?12:9,true));}
    const char* rnames[]={"20","12","8","4"};const int rvalues[]={3,2,1,0};for(size_t i=0;i<ratios.size();++i){auto& b=ratios[i];canvas.addAndMakeVisible(b);b.setButtonText(rnames[i]);b.setName(juce::String("Ratio ")+rnames[i]);b.setTooltip("Click selects ratio. Ctrl + click toggles latched All mode; Ctrl + click again restores the previous ratio.");const int value=rvalues[i];b.onClick=[this,value]{processor.pressRatio(value,juce::ModifierKeys::getCurrentModifiersRealtime().isCtrlDown());timerCallback();};}
    const char* mnames[]={"GR","IN","OUT"};for(size_t i=0;i<meters.size();++i){auto& b=meters[i];canvas.addAndMakeVisible(b);b.setButtonText(mnames[i]);b.setName(juce::String("Meter ")+mnames[i]);b.onClick=[this,i]{choice("meter",static_cast<int>(i));};}
    canvas.addAndMakeVisible(modeButton);modeButton.setName("Model and finish");modeButton.setTooltip("Click to switch Blacky + Black panel / Bluey + Grey panel together.");modeButton.onClick=[this]{choice("model",processor.state.getRawParameterValue("model")->load()>.5f?0:1);};
    for(auto* b:{&power,&compOff,&external})canvas.addAndMakeVisible(b);
    power.onClick=[this]{choice("bypass",processor.state.getRawParameterValue("bypass")->load()>.5f?0:1);};compOff.onClick=[this]{choice("compOff",processor.state.getRawParameterValue("compOff")->load()>.5f?0:1);};external.onClick=[this]{choice("ext",processor.state.getRawParameterValue("ext")->load()>.5f?0:1);};
    setResizable(true,true);setResizeLimits(320,83,1440,372);getConstrainer()->setFixedAspectRatio(w/h);setSize(initial,juce::roundToInt(initial*h/w));timerCallback();startTimerHz(30);
}
FetEditor::~FetEditor(){stopTimer();setLookAndFeel(nullptr);}
void FetEditor::choice(const char* id,int value){auto* a=processor.state.getParameter(id);a->beginChangeGesture();a->setValueNotifyingHost(a->convertTo0to1(static_cast<float>(value)));a->endChangeGesture();timerCallback();}
void FetEditor::timerCallback(){
    const int theme=juce::roundToInt(processor.state.getRawParameterValue("model")->load()),mode=juce::roundToInt(processor.state.getRawParameterValue("meter")->load()),ratio=juce::roundToInt(processor.state.getRawParameterValue("ratio")->load());const int rv[]={3,2,1,0};
    for(size_t i=0;i<ratios.size();++i)ratios[i].setToggleState(ratio==4||ratio==rv[i],juce::dontSendNotification);for(size_t i=0;i<meters.size();++i)meters[i].setToggleState(mode==static_cast<int>(i),juce::dontSendNotification);
    modeButton.setButtonText(theme==0?"BLACKY / BLACK":"BLUEY / GREY");modeButton.setToggleState(theme==1,juce::dontSendNotification);
    power.setToggleState(processor.state.getRawParameterValue("bypass")->load()<.5f,juce::dontSendNotification);compOff.setToggleState(processor.state.getRawParameterValue("compOff")->load()>.5f,juce::dontSendNotification);external.setToggleState(processor.state.getRawParameterValue("ext")->load()>.5f,juce::dontSendNotification);
    if(lastTheme!=theme){lastTheme=theme;look.grey=theme==1;for(size_t i=0;i<labels.size();++i){labels[i].setColour(juce::Label::textColourId,i<4&&theme==1?dark:light);const bool blue=(theme==1)!=(i>=4);knobs[i].setColour(juce::Slider::textBoxTextColourId,blue?juce::Colour(0xff42b4ff):juce::Colour(0xffffa239));}canvas.repaint();}
    float target=mode==0?-processor.reduction.load():juce::jlimit(-24.0f,6.0f,(mode==1?processor.inputMeter.load():processor.outputMeter.load())+18);needle+=(target-needle)*.22f;repaint();
}
void FetEditor::resized(){canvas.setBounds(0,0,960,248);canvas.setTransform(juce::AffineTransform::scale(getWidth()/w));processor.editorWidth.store(getWidth());
    labels[0].setBounds(80,24,130,19);knobs[0].setBounds(77,42,136,127);labels[1].setBounds(225,24,130,19);knobs[1].setBounds(222,42,136,127);
    labels[2].setBounds(370,13,94,17);knobs[2].setBounds(370,26,94,72);labels[3].setBounds(370,98,94,17);knobs[3].setBounds(370,111,94,70);
    for(int i=0;i<4;++i)ratios[static_cast<size_t>(i)].setBounds(485,38+i*30,45,24);
    for(int i=0;i<3;++i)meters[static_cast<size_t>(i)].setBounds(808,38+i*34,44,26);power.setBounds(808,140,44,26);
    compOff.setBounds(30,211,85,23);external.setBounds(130,211,70,23);
    for(int i=4;i<7;++i){const int x=350+(i-4)*82;labels[static_cast<size_t>(i)].setBounds(x,192,70,12);knobs[static_cast<size_t>(i)].setBounds(x,202,70,43);}
    modeButton.setBounds(741,210,175,25);
}
void FetEditor::paint(juce::Graphics& g){g.addTransform(juce::AffineTransform::scale(getWidth()/w));const bool grey=look.grey;const auto text=grey?dark:light;
    g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);g.drawImage(metalImage(),{0,0,w,panelH});g.setColour(juce::Colours::black.withAlpha(grey?.0f:.38f));g.fillRect(0.0f,0.0f,w,panelH);
    g.setGradientFill(juce::ColourGradient(juce::Colours::white.withAlpha(.08f),150,0,juce::Colours::transparentWhite,750,186,false));g.fillRect(0.0f,0.0f,w,panelH);g.setColour(juce::Colours::black.withAlpha(.8f));g.drawRect(1,1,958,184,2);g.setColour(juce::Colours::white.withAlpha(.25f));g.drawLine(3,3,957,3,.8f);
    if(grey){g.setColour(juce::Colour(0xffb4b8ba).withAlpha(.68f));g.fillRect(0.0f,0.0f,w,panelH);}
    for(int y=4;y<186;y+=3){g.setColour(juce::Colours::white.withAlpha(y%9==0?.024f:.009f));g.drawHorizontalLine(y,3,957);}
    g.setGradientFill(juce::ColourGradient(juce::Colours::black.withAlpha(.65f),0,0,juce::Colours::transparentBlack,48,0,false));g.fillRect(0,0,48,186);
    g.setGradientFill(juce::ColourGradient(juce::Colours::transparentBlack,912,0,juce::Colours::black.withAlpha(.65f),960,0,false));g.fillRect(912,0,48,186);
    g.setColour(juce::Colours::white.withAlpha(.16f));g.drawLine(41,5,928,5,.65f);g.setColour(juce::Colours::black.withAlpha(.8f));g.drawLine(41,183,928,183,2);
    for(float x:{18.0f,942.0f})for(float y:{28.0f,156.0f})screw(g,x,y);g.setColour(juce::Colours::black.withAlpha(.35f));g.drawLine(38,7,38,179,1);g.drawLine(932,7,932,179,1);
    g.setColour(text);g.setFont(font(9,true));g.drawText("RATIO",481,12,53,15,juce::Justification::centred);g.drawText("METER",803,16,54,15,juce::Justification::centred);g.drawText("STEREO LIMITING AMPLIFIER",560,160,225,17,juce::Justification::centred);
    for(int k=0;k<2;++k){const float cx=k==0?145.0f:290.0f,cy=95.0f;for(int i=0;i<=10;++i){const float a=juce::MathConstants<float>::pi*1.25f+i/10.0f*juce::MathConstants<float>::pi*1.5f;g.setColour(text.withAlpha(.8f));g.drawLine(cx+std::sin(a)*45,cy-std::cos(a)*45,cx+std::sin(a)*49,cy-std::cos(a)*49,.85f);}g.setFont(font(9));g.drawText("-INF",juce::roundToInt(cx)-65,130,29,12,juce::Justification::centred);g.drawText("0",juce::roundToInt(cx)+38,130,20,12,juce::Justification::centred);}
    const juce::Rectangle<float> meter(559,37,228,113),window(567,44,212,98);g.setColour(juce::Colours::black.withAlpha(.65f));g.fillRoundedRectangle(meter.translated(2,3),4);g.setGradientFill(juce::ColourGradient(juce::Colour(0xff64696b),559,37,juce::Colour(0xff07090a),559,150,false));g.fillRoundedRectangle(meter,4);
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xff16191a),567,44,juce::Colour(0xff51504a),680,142,true));g.fillRoundedRectangle(window,2);g.setColour(juce::Colour(0xff272827));g.drawRoundedRectangle(window,2,1);
    {juce::Graphics::ScopedSaveState clip(g);g.reduceClipRegion(window.toNearestInt().reduced(3));const juce::Point<float> pivot(673,164);const auto point=[&](float a,float r){return juce::Point<float>(pivot.x+std::sin(a)*r,pivot.y-std::cos(a)*r);};
        const int mode=juce::roundToInt(processor.state.getRawParameterValue("meter")->load());const float ticks[]={-20,-10,-7,-5,-3,-1,0,1,3};const juce::Colour ink(0xffe6e2ce);
        const int steps=mode==0?20:16;
        for(int i=0;i<=steps;++i){const bool major=mode==0?i%4==0:i%2==0;float a=-.8f+i*1.6f/static_cast<float>(steps);auto p1=point(a,91),p2=point(a,major?80.0f:86.0f);g.setColour(mode==0?ink.withAlpha(major?1.0f:.55f):(i>12?juce::Colour(0xffdba390):ink));g.drawLine({p1,p2},major?1.1f:.6f);if(major){auto t=point(a,102);g.setFont(font(8));g.drawText(juce::String(mode==0?static_cast<float>(i):ticks[i/2],0),juce::roundToInt(t.x)-10,juce::roundToInt(t.y)-6,20,12,juce::Justification::centred);}}
        g.setColour(ink);g.setFont(font(13,true));g.drawText(mode==0?"dB":"VU",621,104,104,18,juce::Justification::centred);g.setFont(font(7,true));g.drawText(mode==0?"COMPRESSION":"0 VU = -18 dBFS",605,125,136,10,juce::Justification::centred);
        float fraction=needle>=3?1.0f:0.0f;for(int i=1;i<9;++i)if(needle>=ticks[i-1]&&needle<=ticks[i]){fraction=(i-1+(needle-ticks[i-1])/(ticks[i]-ticks[i-1]))/8;break;}
        if(mode==0)fraction=juce::jlimit(0.0f,20.0f,-needle)/20.0f;auto tip=point(-.8f+fraction*1.6f,93);g.setColour(juce::Colours::black.withAlpha(.2f));g.drawLine({pivot.translated(1,1),tip.translated(1,1)},2.3f);g.setColour(juce::Colour(0xfffff1d0));g.drawLine({pivot,tip},1.15f);
        juce::Path reflection;reflection.startNewSubPath(570,47);reflection.lineTo(701,47);reflection.lineTo(644,139);reflection.lineTo(570,139);reflection.closeSubPath();g.setGradientFill(juce::ColourGradient(juce::Colours::white.withAlpha(.065f),570,47,juce::Colours::transparentWhite,680,130,false));g.fillPath(reflection);
    }
    g.setColour(juce::Colours::white.withAlpha(.32f));g.drawLine(561,38,784,38,.7f);g.setColour(juce::Colours::black.withAlpha(.8f));g.drawRoundedRectangle(window.reduced(1),2,2);
    g.setGradientFill(juce::ColourGradient(juce::Colours::black.withAlpha(.23f),567,44,juce::Colours::transparentBlack,567,61,false));g.fillRect(567,44,212,17);
    if(juce::roundToInt(processor.state.getRawParameterValue("meter")->load())==0)drawBusMeter(g,-needle);
    g.setColour(text.withAlpha(.7f));g.setFont(font(8,true));g.drawText("FAST",443,55,28,11,juce::Justification::centredRight);g.drawText("FAST",443,140,28,11,juce::Justification::centredRight);
    g.setColour(juce::Colour(0xff151719));g.fillRect(0.0f,panelH,w,h-panelH);g.setColour(juce::Colour(0xff535759));g.drawLine(0,panelH,w,panelH,1);g.setColour(light);g.setFont(font(8,true));g.drawText("MODEL / FINISH",741,191,175,13,juce::Justification::centred);sv::drawPersonalSignature(g,{617,209,84,21},light);
}
