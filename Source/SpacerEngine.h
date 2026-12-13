// Stromspacer 0.1 DEV — Copyright (C) 2026 Stromschlag Audio. AGPL-3.0.
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <complex>
#include <cstddef>

namespace spacer {
constexpr int bands=28, maxChannels=8;
constexpr double pi=3.14159265358979323846;
inline double db(double x) noexcept {return 20.0*std::log10(std::max(x,1.0e-12));}
inline double gain(double d) noexcept {return std::pow(10.0,d/20.0);}
inline double pole(double ms,double sr) noexcept {return std::exp(-1.0/(0.001*ms*sr));}
inline double clean(double x) noexcept {return std::isfinite(x)?std::clamp(x,-64.0,64.0):0.0;}

// Fixed-frequency topology-preserving SVF. Only the feed-through mix changes.
// A bell is x + (amplitude - 1) * normalisedBandpass(x). No delay line.
struct Coeff {
    double g=0,k=1,a1=1,a2=0,a3=0;
    void set(double f,double sr,double q=2.4) noexcept {
        g=std::tan(pi*f/sr);k=1.0/q;
        a1=1.0/(1.0+g*(g+k));a2=g*a1;a3=g*a2;
    }
    std::complex<double> bandResponse(double f,double sr) const noexcept {
        if(f<=0 || f>=sr*0.5)return {};
        const auto s=std::complex<double>(0,std::tan(pi*f/sr)/g);
        return k*s/(s*s+k*s+1.0);
    }
};
struct State {
    double s1=0,s2=0;
    double band(double x,const Coeff& c) noexcept {
        const double v3=x-s2,v1=c.a1*s1+c.a2*v3,v2=s2+c.a2*s1+c.a3*v3;
        s1=2*v1-s1;s2=2*v2-s2;
        if(std::abs(s1)<1.0e-25)s1=0;
        if(std::abs(s2)<1.0e-25)s2=0;
        return c.k*v1;
    }
};
struct Frame {
    std::array<float,bands> background{},sidechain{},amplitudes{};
    float sideLevel=-120,activity=0;
    bool bus=false,signal=false,bypass=false;
    double sampleRate=48000;
};
// Bounded single-producer/single-consumer queue: never waits, drops on overflow.
struct Monitor {
    static_assert(std::atomic<unsigned>::is_always_lock_free);
    static_assert(std::atomic<bool>::is_always_lock_free);
    std::atomic<bool> enabled{false};
    bool push(const Frame& f) noexcept {
        const auto w=write.load(std::memory_order_relaxed),next=(w+1)%capacity;
        if(next==read.load(std::memory_order_acquire))return false;
        frames[w]=f;write.store(next,std::memory_order_release);return true;
    }
    bool pop(Frame& f) noexcept {
        const auto r=read.load(std::memory_order_relaxed);
        if(r==write.load(std::memory_order_acquire))return false;
        f=frames[r];read.store((r+1)%capacity,std::memory_order_release);return true;
    }
private:
    static constexpr unsigned capacity=8;
    std::array<Frame,capacity> frames{};
    std::atomic<unsigned> write{0},read{0};
};
struct Parameters {float amount=40,focus=65;bool bypass=false;};

class Engine {
public:
    Monitor monitor;
    static constexpr int latencySamples=0;
    void prepare(double rate) noexcept {
        sr=std::isfinite(rate)?std::clamp(rate,8000.0,384000.0):48000.0;
        const double top=std::min(16000.0,sr*0.42);
        for(int b=0;b<bands;++b) {
            frequencies[b]=65*std::pow(top/65.0,double(b)/(bands-1));
            coefficients[b].set(frequencies[b],sr);
            detectorAttack[b]=pole(std::clamp(6000.0/frequencies[b],3.0,28.0),sr);
            detectorRelease[b]=pole(45,sr);
            release[b]=pole(330.0-100.0*double(b)/(bands-1),sr/64.0);
        }
        // Full-band worst case: each bell's magnitude monotonically decreases
        // with amplitude. Bound the stationary composite to 12 dB on a dense
        // grid with 0.25 dB reserve. No online coefficient solving is needed.
        double lo=0,hi=6;
        for(int iteration=0;iteration<20;++iteration) {
            const double trial=(lo+hi)/2,amp=gain(-trial);
            double worst=0;
            for(int j=0;j<2048;++j) {
                const double f=10*std::pow(sr*0.049,double(j)/2047);
                double d=0;
                for(const auto& c:coefficients)d+=db(std::abs(1.0+(amp-1.0)*c.bandResponse(f,sr)));
                worst=std::max(worst,-d);
            }
            if(worst>11.75)hi=trial;else lo=trial;
        }
        perBandLimit=lo;
        amplitude.fill(1);targetAmplitude.fill(1);held.fill(0);hold.fill(0);
        scPower.fill(0);bgPower.fill(0);
        mainFilters={};sideFilters={};backgroundFilters={};
        smooth=pole(12,sr);sideWide=0;activity=0;activityHold=0;tick=0;monitorTick=0;
    }
    double sampleRate() const noexcept {return sr;}
    const std::array<double,bands>& centres() const noexcept {return frequencies;}
    const std::array<double,bands>& appliedAmplitudes() const noexcept {return amplitude;}
    double bandLimit() const noexcept {return perBandLimit;}
    double responseDb(double f) const noexcept {
        double result=0;
        for(int b=0;b<bands;++b)result+=db(std::abs(1.0+(amplitude[b]-1)*coefficients[b].bandResponse(f,sr)));
        return result;
    }
    static double responseDb(const Frame& frame,double f) noexcept {
        const double top=std::min(16000.0,frame.sampleRate*0.42);double result=0;
        for(int b=0;b<bands;++b) {
            Coeff c;c.set(65*std::pow(top/65.0,double(b)/(bands-1)),frame.sampleRate);
            result+=db(std::abs(1.0+(frame.amplitudes[b]-1.0)*c.bandResponse(f,frame.sampleRate)));
        }
        return result;
    }
    template<class T> void process(T* const* main,int channels,int samples,
                                   const T* const* side,int sideChannels,Parameters p) noexcept {
        channels=std::clamp(channels,0,maxChannels);sideChannels=std::clamp(sideChannels,0,maxChannels);
        const bool bus=side!=nullptr && sideChannels>0;
        const double amount=std::isfinite(p.amount)?std::clamp(double(p.amount)*0.01,0.0,1.0):0.0;
        const double focus=std::isfinite(p.focus)?std::clamp(double(p.focus)*0.01,0.0,1.0):0.65;
        for(int i=0;i<samples;++i) {
            std::array<double,maxChannels> in{},sc{};
            double wide=0;
            for(int c=0;c<channels;++c)in[c]=clean(double(main[c][i]));
            if(bus)for(int c=0;c<sideChannels;++c){sc[c]=clean(double(side[c][i]));wide+=sc[c]*sc[c]/sideChannels;}
            sideWide+=0.002*(wide-sideWide);
            for(int b=0;b<bands;++b) {
                double s=0,m=0;
                for(int c=0;c<channels;++c){const double v=backgroundFilters[c][b].band(in[c],coefficients[b]);m+=v*v/std::max(channels,1);}
                for(int c=0;c<sideChannels;++c){const double v=sideFilters[c][b].band(bus?sc[c]:0,coefficients[b]);s+=v*v/std::max(sideChannels,1);}
                const double cs=s>scPower[b]?detectorAttack[b]:detectorRelease[b];
                scPower[b]=s+cs*(scPower[b]-s);
                const double cb=m>bgPower[b]?detectorAttack[b]:detectorRelease[b];
                bgPower[b]=m+cb*(bgPower[b]-m);
            }
            if(tick==0)update(amount,focus,p.bypass,bus);
            tick=(tick+1)%64;
            for(int b=0;b<bands;++b) {
                amplitude[b]=targetAmplitude[b]+smooth*(amplitude[b]-targetAmplitude[b]);
                if(targetAmplitude[b]==1.0 && 1.0-amplitude[b]<1.0e-9)amplitude[b]=1;
            }
            for(int c=0;c<channels;++c) {
                double y=in[c];bool neutral=true;
                for(int b=0;b<bands;++b) {
                    const double v=mainFilters[c][b].band(y,coefficients[b]);
                    y+=(amplitude[b]-1)*v;neutral=neutral && amplitude[b]==1;
                }
                // Preserve the original value including subnormals in neutral
                // operation. Non-finite/absurd inputs are explicitly sanitised.
                if(!neutral || !std::isfinite(double(main[c][i])) || std::abs(double(main[c][i]))>64)main[c][i]=T(y);
            }
            if(++monitorTick>=int(sr/30)) {
                monitorTick=0;
                if(monitor.enabled.load(std::memory_order_relaxed)) {
                    Frame f;f.sampleRate=sr;f.bus=bus;f.bypass=p.bypass;
                    f.sideLevel=float(10*std::log10(std::max(sideWide,1.0e-12)));
                    f.activity=float(activity);f.signal=bus && f.sideLevel>-90;
                    for(int b=0;b<bands;++b) {
                        f.background[b]=float(10*std::log10(std::max(bgPower[b],1.0e-12)));
                        f.sidechain[b]=float(10*std::log10(std::max(scPower[b],1.0e-12)));
                        f.amplitudes[b]=float(amplitude[b]);
                    }
                    monitor.push(f);
                }
            }
        }
    }
private:
    double sr=48000,perBandLimit=2.5,smooth=0,sideWide=0,activity=0;
    int tick=0,monitorTick=0,activityHold=0;
    std::array<double,bands> frequencies{},scPower{},bgPower{},detectorAttack{},detectorRelease{},release{};
    std::array<double,bands> amplitude{},targetAmplitude{},held{};
    std::array<int,bands> hold{};
    std::array<Coeff,bands> coefficients{};
    std::array<std::array<State,bands>,maxChannels> mainFilters{},sideFilters{},backgroundFilters{};
    void update(double amount,double focus,bool bypass,bool bus) noexcept {
        const double level=10*std::log10(std::max(sideWide,1.0e-16));
        const double active=bus?std::clamp((level+84)/14,0.0,1.0):0;
        if(active>activity){activity=active;activityHold=int(sr*0.09/64);}
        else if(activityHold>0)--activityHold;
        else activity*=pole(220,sr/64);
        if(activity<1.0e-6)activity=0;
        const double maxSc=*std::max_element(scPower.begin(),scPower.end());
        const double maxBg=*std::max_element(bgPower.begin(),bgPower.end());
        std::array<double,bands> curve{};
        for(int b=0;b<bands;++b) {
            // Actual voice spectrum remains the basis at every FOCUS value.
            const double spectral=std::pow(std::clamp(scPower[b]/std::max(maxSc,1.0e-15),0.0,1.0),0.65);
            const double f=frequencies[b];
            const double importance=0.22+0.78*std::exp(-0.5*std::pow(std::log(f/2100)/1.05,2));
            const double competition=std::sqrt(std::clamp(bgPower[b]/std::max(maxBg*0.15,1.0e-15),0.0,1.0));
            const double ratio=std::clamp(bgPower[b]/std::max(scPower[b]*0.03,1.0e-15),0.0,1.0);
            const double masking=competition*std::sqrt(ratio);
            curve[b]=spectral*((1-focus)+focus*importance*masking);
        }
        for(int b=0;b<bands;++b) {
            const double blended=0.25*curve[std::max(0,b-1)]+0.5*curve[b]+0.25*curve[std::min(bands-1,b+1)];
            const double wanted=(bypass||amount==0||!bus)?0:amount*activity*blended;
            if(wanted>held[b]){held[b]=wanted;hold[b]=int(sr*0.065/64);}
            else if(hold[b]>0 && bus && !bypass && amount>0)--hold[b];
            else held[b]=wanted+release[b]*(held[b]-wanted);
            if(held[b]<1.0e-7 || bypass || amount==0)held[b]=0;
            targetAmplitude[b]=gain(-perBandLimit*held[b]);
        }
    }
};
}
