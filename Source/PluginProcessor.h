// Copyright (C) 2026 Stromschlag Audio. AGPL-3.0.
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "SpacerEngine.h"
#include "EditorGeometry.h"
class StromspacerProcessor final : public juce::AudioProcessor {
public:
    StromspacerProcessor();
    void prepareToPlay(double,int) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer&) override {process(b,false);}
    void processBlock(juce::AudioBuffer<double>& b,juce::MidiBuffer&) override {process(b,false);}
    void processBlockBypassed(juce::AudioBuffer<float>& b,juce::MidiBuffer&) override {process(b,true);}
    void processBlockBypassed(juce::AudioBuffer<double>& b,juce::MidiBuffer&) override {process(b,true);}
    bool supportsDoublePrecisionProcessing() const override {return true;}
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override {return true;}
    const juce::String getName() const override {return "Stromspacer";}
    bool acceptsMidi() const override {return false;}
    bool producesMidi() const override {return false;}
    double getTailLengthSeconds() const override {return 1.0;} // Conservative IIR decay; transport remains 0 samples.
    int getNumPrograms() override {return 1;}
    int getCurrentProgram() override {return 0;}
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override {return "Default";}
    void changeProgramName(int,const juce::String&) override {}
    juce::AudioProcessorParameter* getBypassParameter() const override {return parameters.getParameter("spacer.bypass");}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*,int) override;
    juce::AudioProcessorValueTreeState parameters;
    spacer::Engine engine;
    int editorSide() const noexcept {return uiSide.load(std::memory_order_relaxed);}
    void rememberEditorSide(int v) {uiSide.store(live::EditorGeometry::limit(v),std::memory_order_relaxed);}
private:
    std::atomic<int> uiSide{660};
    std::atomic<float> *amount=nullptr,*focus=nullptr,*bypass=nullptr;
    template<class T> void process(juce::AudioBuffer<T>& b,bool hostBypass) noexcept {
        auto main=getBusBuffer(b,false,0);
        const auto p=spacer::Parameters{amount->load(std::memory_order_relaxed),focus->load(std::memory_order_relaxed),hostBypass||bypass->load(std::memory_order_relaxed)>0.5f};
        if(getBusCount(true)>1 && getBus(true,1)->isEnabled()) {
            auto side=getBusBuffer(b,true,1);
            engine.process(main.getArrayOfWritePointers(),main.getNumChannels(),main.getNumSamples(),side.getArrayOfReadPointers(),side.getNumChannels(),p);
        } else engine.process(main.getArrayOfWritePointers(),main.getNumChannels(),main.getNumSamples(),static_cast<const T* const*>(nullptr),0,p);
    }
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StromspacerProcessor)
};
