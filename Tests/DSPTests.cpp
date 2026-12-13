// Copyright (C) 2026 Stromschlag Audio. AGPL-3.0.
#include "SpacerEngine.h"
#include "Test.h"
#include <chrono>
#include <cstdlib>
#include <new>
#include <random>
#include <vector>
static bool track=false;static size_t allocations=0;
void* operator new(std::size_t n){if(track)++allocations;if(auto* p=std::malloc(n?n:1))return p;throw std::bad_alloc();}
void* operator new[](std::size_t n){return ::operator new(n);}
void operator delete(void* p) noexcept {std::free(p);}
void operator delete[](void* p) noexcept {std::free(p);}
void operator delete(void* p,std::size_t) noexcept {std::free(p);}
void operator delete[](void* p,std::size_t) noexcept {std::free(p);}
using namespace spacer;
struct Rig {
    Engine e;
    std::array<double,257> l{},r{},s{},t{};
    double* main[2]{l.data(),r.data()};const double* side[2]{s.data(),t.data()};
    long long position=0;double sr=48000;
    explicit Rig(double rate=48000):sr(rate){e.prepare(sr);}
    void run(double seconds,double voiceFrequency,double backgroundFrequency,Parameters p,int sc=1,double sideGain=0.1) {
        const auto count=static_cast<int>(seconds*sr);
        for(int start=0;start<count;start+=257) {
            const int n=std::min(257,count-start);
            for(int i=0;i<n;++i){const double time=double(position+i)/sr;l[i]=0.2*std::sin(2*pi*backgroundFrequency*time);r[i]=-0.7*l[i];s[i]=sideGain*std::sin(2*pi*voiceFrequency*time);t[i]=-s[i];}
            track=true;e.process(main,2,n,sc?side:nullptr,sc,p);track=false;position+=n;
        }
    }
};
void neutrality() {
    for(double rate:{44100.,48000.,96000.,192000.}) {
        Rig r(rate);
        for(int n:{1,7,64,257}) {
            for(int i=0;i<n;++i){r.l[i]=(i%2?1:-1)*double(i+1)/500;r.r[i]=-r.l[i];r.s[i]=0.25;}
            const auto left=r.l,right=r.r;
            r.e.process(r.main,2,n,static_cast<const double* const*>(nullptr),0,{100,100,false});
            CHECK(r.l==left && r.r==right);
            r.e.process(r.main,2,n,r.side,1,{0,100,false});CHECK(r.l==left && r.r==right);
        }
        r.run(0.5,1000,1000,{100,0,false});CHECK(r.e.responseDb(1000)<-1);
        r.run(9,0,1000,{100,0,false},0);
        CHECK(r.e.responseDb(1000)==0);
        for(int i=0;i<257;++i)r.l[i]=0.123456789123;
        r.e.process(r.main,2,257,static_cast<const double* const*>(nullptr),0,{100,100,false});
        for(auto x:r.l)CHECK(x==0.123456789123);
    }
    std::cout<<"Neutral: bit exact without sidechain, at Amount 0, and after 9 s release; 44.1/48/96/192 kHz\n";
}
void latencyAndLeak() {
    for(double rate:{44100.,48000.,96000.,192000.}) {
        Rig r(rate);r.run(0.2,1000,1000,{100,0,false});
        // Reset signal-filter history while keeping a developed detector/EQ
        // by first allowing the main signal to become silent under steady SC.
        for(int block=0;block<100;++block){r.l.fill(0);r.r.fill(0);r.e.process(r.main,2,257,r.side,1,{100,0,false});}
        r.l.fill(0);r.r.fill(0);r.l[0]=1;r.r[0]=1;
        r.e.process(r.main,2,257,r.side,1,{100,0,false});
        CHECK(r.l[0]>0.1);CHECK(Engine::latencySamples==0);
        CHECK(std::max_element(r.l.begin(),r.l.end())==r.l.begin());
    }
    Rig leak;
    for(int j=0;j<800;++j){leak.l.fill(0);leak.r.fill(0);leak.s.fill(0.5);leak.e.process(leak.main,2,257,leak.side,1,{100,100,false});for(auto x:leak.l)CHECK(x==0);for(auto x:leak.r)CHECK(x==0);}
    std::cout<<"Transport: first output at sample 0 with active EQ; sidechain leakage exactly 0\n";
}
void selectivity() {
    Rig classic;classic.run(2,1000,1000,{100,0,false});
    const auto near=classic.e.responseDb(1000),far=classic.e.responseDb(80);
    CHECK(near<-2);CHECK(far>near+2);
    std::cout<<"Classic 1 kHz voice: cut "<<near<<" dB at 1 kHz; "<<far<<" dB at 80 Hz\n";
    Rig bassClassic,bassFocus;
    bassClassic.run(2,100,100,{100,0,false});bassFocus.run(2,100,100,{100,100,false});
    CHECK(bassFocus.e.responseDb(100)>bassClassic.e.responseDb(100)+1);
    Rig unmatchedClassic,unmatchedFocus;
    unmatchedClassic.run(2,1000,100,{100,0,false});unmatchedFocus.run(2,1000,100,{100,100,false});
    CHECK(unmatchedFocus.e.responseDb(1000)>unmatchedClassic.e.responseDb(1000)+1);
    std::cout<<"Bass protection: "<<bassClassic.e.responseDb(100)<<" -> "<<bassFocus.e.responseDb(100)<<" dB; low competition: "<<unmatchedClassic.e.responseDb(1000)<<" -> "<<unmatchedFocus.e.responseDb(1000)<<" dB\n";
    double previous=-100;
    for(float focus:{0.f,25.f,50.f,75.f,100.f}){Rig r;r.run(1,100,100,{70,focus,false});const double value=r.e.responseDb(100);CHECK(value>=previous);previous=value;}
    Rig quiet;quiet.run(1,2000,2000,{100,100,false},1,0.0005);CHECK(quiet.e.responseDb(2000)<-0.25);
    Rig noLeak;noLeak.run(2,1000,0,{100,100,false});CHECK(std::abs(noLeak.e.responseDb(1000))<0.001);
    std::cout<<"FOCUS continuous/monotonic; quiet -69 dBFS voice detected; no competition gives neutral focused EQ\n";
}
void stabilityAndBound() {
    std::mt19937 rng(193);std::uniform_real_distribution<double> noise(-0.2,0.2);
    for(double sr:{8000.,22050.,44100.,48000.,96000.,192000.}) {
        Rig r(sr);
        for(int block=0;block<500;++block) {
            for(int i=0;i<257;++i){r.l[i]=noise(rng);r.r[i]=r.l[i];r.s[i]=noise(rng);r.t[i]=-r.s[i];}
            r.e.process(r.main,2,257,r.side,2,{100,0,false});
            for(int i=0;i<257;++i){CHECK(std::isfinite(r.l[i]));CHECK(r.l[i]==r.r[i]);CHECK(std::abs(r.l[i])<2);}
        }
        double maximum=0;
        for(int j=0;j<8000;++j)maximum=std::max(maximum,-r.e.responseDb(10*std::pow(sr*0.049,double(j)/7999)));
        CHECK(maximum<=12.0);
        std::cout<<sr<<" Hz: measured stationary worst cut "<<maximum<<" dB; per-bell cap "<<r.e.bandLimit()<<" dB\n";
        for(int block=0;block<100;++block) {
            r.run(0.005,block%2?700:3200,1000,{block%2?0.f:100.f,float(block%101),block%9==0},block%3);
            for(auto v:r.l)CHECK(std::isfinite(v));
        }
    }
}
void bypassAndStereo() {
    Rig r;r.run(0.3,1000,1000,{100,0,false});r.run(0.5,1000,1000,{100,0,true});CHECK(r.e.responseDb(1000)==0);
    Rig anti;anti.run(1,1000,1000,{100,0,false},2);CHECK(anti.e.responseDb(1000)<-1);
    for(int i=0;i<257;++i)CHECK(std::abs(anti.r[i]+0.7*anti.l[i])<1.0e-12);
    std::cout<<"Full bypass neutral after smoothing; anti-phase stereo sidechain detected; stereo ratio preserved\n";
}
void performance() {
    Rig r;const auto start=std::chrono::steady_clock::now();r.run(10,1000,1000,{40,65,false},2);
    const double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    std::cout<<"CPU benchmark: "<<seconds<<" s / 10 s stereo audio, "<<seconds*10<<" % of one core (includes synthesis)\n";
}
void blockInvariance() {
    constexpr int n=12000;
    std::vector<double> source(n),sc(n),reference;
    for(int i=0;i<n;++i){source[i]=0.1*std::sin(2*pi*700*i/48000);sc[i]=i%4000<2300?0.1*std::sin(2*pi*1700*i/48000):0;}
    for(int size:{1,17,64,257,1024}) {
        Engine e;e.prepare(48000);auto out=source;
        for(int i=0;i<n;i+=size){double* m[1]{out.data()+i};const double* s[1]{sc.data()+i};e.process(m,1,std::min(size,n-i),s,1,{73,82,false});}
        if(reference.empty())reference=out;else CHECK(reference==out);
    }
    std::cout<<"Block partition invariance: bit identical at 1/17/64/257/1024 samples\n";
}
void timing() {
    Rig r;r.run(0.8,1000,1000,{100,0,false});const double active=-r.e.responseDb(1000);
    r.run(0.03,0,1000,{100,0,false},1,0);const double shortPause=-r.e.responseDb(1000);
    CHECK(shortPause>active*0.7);
    r.run(3.0,0,1000,{100,0,false},1,0);const double longPause=-r.e.responseDb(1000);CHECK(longPause<0.1);
    std::cout<<"Pause response: active "<<active<<" dB, after 30 ms "<<shortPause<<" dB, after 3.03 s "<<longPause<<" dB\n";
}
int main(){try{neutrality();latencyAndLeak();selectivity();stabilityAndBound();bypassAndStereo();blockInvariance();timing();performance();CHECK(allocations==0);std::cout<<"Audio-thread new allocations: "<<allocations<<"; ALL DSP CHECKS PASSED\n";return 0;}catch(const std::exception& e){track=false;std::cerr<<e.what()<<'\n';return 1;}}
