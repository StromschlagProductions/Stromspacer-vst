// Copyright (C) 2026 Stromschlag Audio. AGPL-3.0.
#include "PluginProcessor.h"
#include "PluginEditor.h"
namespace {
juce::AudioProcessorValueTreeState::ParameterLayout layout() {
    juce::AudioProcessorValueTreeState::ParameterLayout l;
    l.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"spacer.amount",1},"Amount",juce::NormalisableRange<float>(0,100,0.01f),40));
    l.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"spacer.focus",1},"Focus",juce::NormalisableRange<float>(0,100,0.01f),65));
    l.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"spacer.bypass",1},"Bypass",false));
    return l;
}
}
StromspacerProcessor::StromspacerProcessor():AudioProcessor(BusesProperties()
    .withInput("Background",juce::AudioChannelSet::stereo(),true)
    .withOutput("Background",juce::AudioChannelSet::stereo(),true)
    .withInput("Dialogue Sidechain",juce::AudioChannelSet::stereo(),false)),
    parameters(*this,nullptr,"StromspacerState",layout()) {
    amount=parameters.getRawParameterValue("spacer.amount");focus=parameters.getRawParameterValue("spacer.focus");bypass=parameters.getRawParameterValue("spacer.bypass");
    setLatencySamples(0);
}
void StromspacerProcessor::prepareToPlay(double sr,int) {engine.prepare(sr);setLatencySamples(0);}
bool StromspacerProcessor::isBusesLayoutSupported(const BusesLayout& l) const {
    const auto main=l.getMainInputChannelSet();
    if(main.isDisabled() || main!=l.getMainOutputChannelSet() || main.size()>spacer::maxChannels)return false;
    return l.inputBuses.size()<2 || l.inputBuses[1].size()<=spacer::maxChannels;
}
juce::AudioProcessorEditor* StromspacerProcessor::createEditor(){return new StromspacerEditor(*this);}
void StromspacerProcessor::getStateInformation(juce::MemoryBlock& b) {
    auto state=parameters.copyState();state.setProperty("editorSide",editorSide(),nullptr);state.setProperty("schema",1,nullptr);
    if(auto xml=state.createXml())copyXmlToBinary(*xml,b);
}
void StromspacerProcessor::setStateInformation(const void* data,int bytes) {
    if(auto xml=getXmlFromBinary(data,bytes)) {
        if(!xml->hasTagName("StromspacerState"))return;
        auto state=juce::ValueTree::fromXml(*xml);
        const int side=int(state.getProperty("editorSide",660));
        parameters.replaceState(state);rememberEditorSide(side);
    }
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new StromspacerProcessor();}
