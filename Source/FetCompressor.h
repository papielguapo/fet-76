#pragma once
#include "RecoveredTables.h"
#include <algorithm>
#include <array>
#include <cmath>
namespace fet76 {
struct Settings {float input=-30,output=-18,attack=3,release=4,mix=1,trim=0,scHz=20;int ratio=0,model=0;bool compOff=false,bypass=false;};
class Compressor {
public:
    static double gain(double db){return std::pow(10.0,db/20);}
    static double table(const std::array<double,17>& values,double attenuation){
        attenuation=std::clamp(attenuation,0.0,60.0);for(size_t i=1;i<values.size();++i)if(attenuation<=recovered::knots[i]){const auto t=(attenuation-recovered::knots[i-1])/(recovered::knots[i]-recovered::knots[i-1]);return values[i-1]+t*(values[i]-values[i-1]);}return values.back();
    }
    static double time(const std::array<double,7>& values,double knob){knob=std::clamp(knob,1.0,7.0)-1;const auto i=static_cast<size_t>(knob);if(i>=6)return values[6];return values[i]+(knob-i)*(values[i+1]-values[i]);}
    void prepare(double rate){sr=std::max(8000.0,rate);env={};hpX={};hpY={};colourLow={};dcX={};dcY={};gr=0;primed=false;set(Settings{});primed=false;}
    void set(Settings v){
        v.model=std::clamp(v.model,0,1);v.ratio=std::clamp(v.ratio,0,4);v.input=std::clamp(v.input,-60.0f,0.0f);v.output=std::clamp(v.output,-60.0f,0.0f);v.attack=std::clamp(v.attack,1.0f,7.0f);v.release=std::clamp(v.release,1.0f,7.0f);v.mix=std::clamp(v.mix,0.0f,1.0f);v.trim=std::clamp(v.trim,-18.0f,18.0f);v.scHz=std::clamp(v.scHz,20.0f,500.0f);settings=v;
        const auto& m=v.model==0?recovered::blacky:recovered::bluey;const auto& t=v.ratio==4?m.all:m.normal;
        // Native internal-stage curves, normalized to Blacky's default controls. Net calibration is our own.
        targetIn=table(m.input,-v.input)*m.inputScale/(table(recovered::blacky.input,30)*recovered::blacky.inputScale);
        targetOut=table(m.output,-v.output)*m.outputScale/(table(recovered::blacky.output,18)*recovered::blacky.outputScale);
        const std::array<const std::array<double,7>*,3> attacks {&t.attack_ms_1,&t.attack_ms_2,&t.attack_ms_3},releases {&t.release_ms_1,&t.release_ms_2,&t.release_ms_3};
        for(size_t i=0;i<3;++i){ac[i]=std::exp(-1.0/(sr*.001*std::max(.01,time(*attacks[i],v.attack))));rc[i]=std::exp(-1.0/(sr*.001*std::max(.01,time(*releases[i],v.release))));}
        const double weight=std::clamp(time(t.attack_weight,v.attack),0.0,0.6);weights={1.0-weight,weight*.8,weight*.2};
        const double ratios[]={4,8,12,20,12},thresholds[]={-18,-16,-14,-12,-18};ratio=ratios[v.ratio];threshold=thresholds[v.ratio];
        targetMix=v.mix;targetTrim=gain(v.trim);targetComp=v.compOff?0:1;targetActive=v.bypass?0:1;targetBlue=v.model==1?1:0;
        smooth=std::exp(-1.0/(sr*.01));ramp=std::exp(-1.0/(sr*.002));hp=std::exp(-6.283185307179586*v.scHz/sr);lp=std::exp(-6.283185307179586*3200/sr);dc=std::exp(-6.283185307179586*5/sr);
        if(!primed){inGain=targetIn;outGain=targetOut;mix=targetMix;trim=targetTrim;comp=targetComp;active=targetActive;blue=targetBlue;primed=true;}
    }
    std::array<float,2> tick(float left,float right,float sideLeft,float sideRight){
        inGain=follow(inGain,targetIn,smooth);outGain=follow(outGain,targetOut,smooth);mix=follow(mix,targetMix,smooth);trim=follow(trim,targetTrim,smooth);comp=follow(comp,targetComp,ramp);active=follow(active,targetActive,ramp);blue=follow(blue,targetBlue,smooth);
        if(std::abs(active-targetActive)<1e-8)active=targetActive;if(std::abs(inGain-targetIn)<1e-12)inGain=targetIn;if(std::abs(outGain-targetOut)<1e-12)outGain=targetOut;
        double input[]={std::isfinite(left)?left:0,std::isfinite(right)?right:0},side[]={std::isfinite(sideLeft)?sideLeft:0,std::isfinite(sideRight)?sideRight:0};
        for(size_t c=0;c<2;++c){side[c]*=inGain;const double filtered=hp*(hpY[c]+side[c]-hpX[c]);hpX[c]=side[c];hpY[c]=filtered;if(settings.scHz>20)side[c]=filtered;}
        const double level=20*std::log10(std::max(1e-12,std::max(std::abs(side[0]),std::abs(side[1]))));const double over=level-threshold,knee=settings.ratio==4?3:5;
        double requested=0;if(over>knee*.5)requested=(1-1/ratio)*over;else if(over>-knee*.5)requested=(1-1/ratio)*(over+knee*.5)*(over+knee*.5)/(2*knee);
        double reduction=0;for(size_t i=0;i<3;++i){env[i]=follow(env[i],requested,requested>env[i]?ac[i]:rc[i]);if(env[i]<1e-12)env[i]=0;reduction+=weights[i]*env[i];}
        gr=reduction*comp*active;const double attenuation=gain(-reduction*comp);std::array<float,2> result {};
        for(size_t c=0;c<2;++c){
            double x=input[c]*inGain;colourLow[c]=follow(colourLow[c],x,lp);x+=(x-colourLow[c])*(.015+.025*blue);
            x*=attenuation;const double drive=.65+.4*blue+(settings.ratio==4?.75:0),bias=.015*blue;
            // Independent, DC-blocked FET-like colour; not the recovered Waves nonlinear circuit.
            const double coloured=(std::tanh(x*drive+bias)-std::tanh(bias))/(drive*(1-std::tanh(bias)*std::tanh(bias)));
            const double filtered=coloured-dcX[c]+dc*dcY[c];dcX[c]=coloured;dcY[c]=filtered;
            const double wet=filtered*outGain;const double processed=((1-mix)*input[c]+mix*wet)*trim;
            result[c]=static_cast<float>(input[c]+active*(processed-input[c]));
        }return result;
    }
    float gainReduction()const{return static_cast<float>(gr);}
private:
    static double follow(double old,double target,double c){return target+c*(old-target);}
    Settings settings;double sr=48000,gr=0,ratio=4,threshold=-18,smooth=0,ramp=0,hp=0,lp=0,dc=0;
    double inGain=1,outGain=1,mix=1,trim=1,comp=1,active=1,blue=0,targetIn=1,targetOut=1,targetMix=1,targetTrim=1,targetComp=1,targetActive=1,targetBlue=0;
    std::array<double,3> env {},ac {},rc {},weights {};std::array<double,2> hpX {},hpY {},colourLow {},dcX {},dcY {};bool primed=false;
};
}
