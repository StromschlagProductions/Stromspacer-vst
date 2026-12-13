// Copyright (C) 2026 Stromschlag Audio. AGPL-3.0.
#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Test.h"
#include <iostream>
int main(){try{
    juce::ScopedJuceInitialiser_GUI gui;
    for(int main:{1,2,6,8})for(int sc:{0,1,2}) {
        StromspacerProcessor p;auto layout=p.getBusesLayout();
        layout.inputBuses.set(0,juce::AudioChannelSet::canonicalChannelSet(main));layout.outputBuses.set(0,layout.inputBuses[0]);
        layout.inputBuses.set(1,sc?juce::AudioChannelSet::canonicalChannelSet(sc):juce::AudioChannelSet::disabled());
        CHECK(p.setBusesLayout(layout));p.prepareToPlay(48000,512);CHECK(p.getLatencySamples()==0);
        juce::AudioBuffer<float> b(main+sc,512);juce::MidiBuffer midi;b.clear();
        for(int i=0;i<512;++i)b.setSample(0,i,i==0?1.f:0.f);
        p.processBlock(b,midi);CHECK(b.getSample(0,0)==1);
        p.prepareToPlay(48000,512); // Isolate leakage from the preceding impulse's IIR state.
        for(int block=0;block<100;++block){b.clear();if(sc)for(int i=0;i<512;++i)b.setSample(main,i,0.1f*std::sin(float(2*spacer::pi*i*1000/48000)));p.processBlock(b,midi);for(int c=0;c<main;++c)for(int i=0;i<512;++i)CHECK(b.getSample(c,i)==0);}
    }
    StromspacerProcessor p;
    auto* a=p.parameters.getParameter("spacer.amount");a->setValueNotifyingHost(a->convertTo0to1(73.5f));p.rememberEditorSide(825);
    juce::MemoryBlock state;p.getStateInformation(state);StromspacerProcessor restored;restored.setStateInformation(state.getData(),int(state.getSize()));
    CHECK(std::abs(restored.parameters.getRawParameterValue("spacer.amount")->load()-73.5f)<0.001f);CHECK(restored.editorSide()==825);
    restored.prepareToPlay(44100,64);CHECK(restored.getLatencySamples()==0);
    CHECK(restored.getBypassParameter()!=nullptr);CHECK(restored.supportsDoublePrecisionProcessing());
    std::unique_ptr<juce::AudioProcessorEditor> editor(restored.createEditor());
    int expected=825;
    if(const auto* screen=juce::Desktop::getInstance().getDisplays().getDisplayForRect(editor->getScreenBounds()))expected=live::EditorGeometry::fitToScreen(825,screen->userArea.getWidth(),screen->userArea.getHeight());
    CHECK(editor->getWidth()==expected);
    auto* actual=static_cast<StromspacerEditor*>(editor.get());
    for(int side:{495,660,825,990,1320}){editor->setSize(side,side);CHECK(restored.editorSide()==side);CHECK(actual->layoutProblems().isEmpty());}
    editor.reset();editor.reset(restored.createEditor());CHECK(editor->getWidth()<=1320);
    std::cout<<"Processor: mono/stereo/5.1/7.1 x disabled/mono/stereo sidechain; no leakage; host latency 0; state/parameters; editor scale/recall PASSED\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
