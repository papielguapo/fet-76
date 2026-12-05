#include "FetCompressor.h"
#include <iostream>
#include <stdexcept>
static void check(bool yes,const char* why){if(!yes)throw std::runtime_error(why);}
static double reduction(fet76::Settings s){fet76::Compressor c;c.prepare(48000);c.set(s);for(int i=0;i<96000;++i)c.tick(.5f,.5f,.5f,.5f);return c.gainReduction();}
int main(){try{
    fet76::Settings s;fet76::Compressor c;c.prepare(48000);c.set(s);
    for(int i=0;i<10000;++i){auto y=c.tick(0,0,0,0);check(y[0]==0&&y[1]==0,"Silence must stay silent");}
    s.bypass=true;c.set(s);for(int i=0;i<10000;++i)c.tick(.3f,-.2f,.3f,-.2f);auto y=c.tick(.31f,-.21f,.31f,-.21f);check(y[0]==.31f&&y[1]==-.21f,"Settled bypass must be exact");
    s.bypass=false;s.mix=0;c.prepare(48000);c.set(s);for(int i=0;i<10000;++i)y=c.tick(.31f,-.21f,.31f,-.21f);check(y[0]==.31f&&y[1]==-.21f,"Dry mix must be exact at unity trim");
    s.mix=1;s.input=-30;s.ratio=0;double base=reduction(s);check(base>1,"Input above threshold must compress");s.input=-45;check(reduction(s)<base,"Input attenuation must reduce detector drive");
    s.input=-30;s.compOff=true;check(reduction(s)==0,"Comp Off must remove gain reduction");s.compOff=false;
    s.input=-60;c.prepare(48000);c.set(s);for(int i=0;i<5000;++i)y=c.tick(.5f,.5f,.5f,.5f);check(std::abs(y[0])<1e-8,"Input minimum must reach silence");
    s.input=-30;s.output=-60;c.prepare(48000);c.set(s);for(int i=0;i<5000;++i)y=c.tick(.5f,.5f,.5f,.5f);check(std::abs(y[0])<1e-8,"Output minimum must reach silence");
    s={};s.attack=1;fet76::Compressor slow,fast;slow.prepare(48000);slow.set(s);s.attack=7;fast.prepare(48000);fast.set(s);for(int i=0;i<240;++i){slow.tick(.5f,.5f,.5f,.5f);fast.tick(.5f,.5f,.5f,.5f);}check(fast.gainReduction()>slow.gainReduction(),"Attack 7 must react faster than attack 1");
    s={};c.prepare(48000);c.set(s);for(int i=0;i<96000;++i)c.tick(.5f,.5f,.5f,.5f);double before=c.gainReduction();for(int i=0;i<192000;++i)c.tick(0,0,0,0);check(c.gainReduction()<before*.1,"Detector must recover");
    for(double sr:{32000.,44100.,48000.,96000.,192000.})for(int model=0;model<2;++model)for(int ratio=0;ratio<5;++ratio)for(float control:{1.f,4.f,7.f}){
        s={};s.model=model;s.ratio=ratio;s.attack=control;s.release=control;s.input=0;s.output=0;c.prepare(sr);c.set(s);for(int i=0;i<8192;++i){float x=i%127==0?4.0f:.3f;auto z=c.tick(x,-x,x,-x);check(std::isfinite(z[0])&&std::isfinite(z[1]),"All model/ratio/timing combinations must stay finite");}}
    std::cout<<"PASS: silence, exact bypass/dry mix, gain attenuation, Comp Off, attack direction, release and 150 model/ratio/rate/timing combinations\n";return 0;
}catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}}
