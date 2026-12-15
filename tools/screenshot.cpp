// Render the actual JUCE editor, using explicitly synthetic test signals.
#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <iostream>
int main(int argc,char** argv) {
    juce::ScopedJuceInitialiser_GUI gui;if(argc!=2)return 1;
    juce::File out(juce::String::fromUTF8(argv[1]));out.createDirectory();
    StromspacerProcessor p;auto l=p.getBusesLayout();l.inputBuses.set(1,juce::AudioChannelSet::mono());if(!p.setBusesLayout(l))return 2;p.prepareToPlay(48000,512);
    std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditor());auto* actual=static_cast<StromspacerEditor*>(editor.get());
    juce::AudioBuffer<float> b(3,512);juce::MidiBuffer midi;
    for(int percent:{75,100,125,150,200}) {
        const int side=660*percent/100;editor->setSize(side,side);
        for(int block=0;block<180;++block) {
            for(int i=0;i<512;++i){const double t=double(block*512+i)/48000.;double voice=0,music=0;for(int h=1;h<=32;++h){voice+=0.07/h*std::sin(2*spacer::pi*147*h*t);music+=0.035/std::sqrt(h)*std::sin(2*spacer::pi*109*h*t);}b.setSample(0,i,float(music));b.setSample(1,i,float(music*0.7+0.03*std::sin(2*spacer::pi*83*t)));b.setSample(2,i,float(voice));}
            p.processBlock(b,midi);if(block%8==0)actual->refreshVisualisation();
        }
        actual->refreshVisualisation();auto issues=actual->layoutProblems();if(!issues.isEmpty()){std::cerr<<issues.joinIntoString("\n")<<'\n';return 3;}
        auto file=out.getChildFile("Stromspacer-0.1.1-DEV-"+juce::String(percent)+".png");file.deleteFile();juce::FileOutputStream stream(file);
        if(!stream.openedOk()||!juce::PNGImageFormat().writeImageToStream(editor->createComponentSnapshot(editor->getLocalBounds(),true,1),stream))return 4;
        std::cout<<file.getFileName()<<": "<<side<<" x "<<side<<"; layout passed; real JUCE editor / synthetic harmonic input\n";
    }
    editor->setSize(660,660);auto hi=out.getChildFile("Stromspacer-0.1.1-DEV-100-HiDPI.png");hi.deleteFile();juce::FileOutputStream stream(hi);
    if(!juce::PNGImageFormat().writeImageToStream(editor->createComponentSnapshot(editor->getLocalBounds(),true,2),stream))return 5;
    return 0;
}
