// Actual JUCE editor, real ButtonAttachment, message loop, rendered pixels.
#include "PluginEditor.h"
#include "Test.h"
#include <iostream>
#include <thread>
class Suite final : private juce::Timer {
public:
    explicit Suite(juce::File directory):out(directory) {
        out.createDirectory();p.prepareToPlay(48000,64);
        reopen();
        started=juce::Time::getMillisecondCounter();startTimer(30);
    }
    int result=1;
private:
    StromspacerProcessor p;std::unique_ptr<juce::AudioProcessorEditor> editor;
    juce::Button* button=nullptr;juce::MemoryBlock on,off;juce::File out;
    int phase=0;juce::uint32 started=0,changed=0;juce::Array<juce::var> records;
    static juce::Button* find(juce::Component& c) {
        if(c.getComponentID()=="spacer.bypass")return dynamic_cast<juce::Button*>(&c);
        for(auto* child:c.getChildren())if(auto* b=find(*child))return b;
        return nullptr;
    }
    void reopen(){
        editor.reset();editor.reset(p.createEditor());editor->setSize(660,660);
       #if JUCE_WINDOWS
        editor->setTopLeftPosition(20,20);
        editor->addToDesktop(juce::ComponentPeer::windowIsTemporary);
        editor->setVisible(true);
       #endif
        button=find(*editor);CHECK(button);
    }
    void automate(bool value) {
        std::thread worker([this,value]{auto* a=p.getBypassParameter();a->beginChangeGesture();a->setValueNotifyingHost(value?1.f:0.f);a->endChangeGesture();});worker.join();
    }
    void capture(const juce::String& name,bool expected) {
        CHECK(button->getToggleState()==expected);
        CHECK((p.parameters.getRawParameterValue("spacer.bypass")->load()>0.5f)==expected);
        const auto base=expected?live::selected:live::control;
        CHECK(button->findColour(expected?juce::TextButton::buttonOnColourId:juce::TextButton::buttonColourId)==base);
        CHECK(button->findColour(juce::TextButton::textColourOnId)==live::text);
        CHECK(button->findColour(juce::TextButton::textColourOffId)==live::text);
        auto* e=static_cast<StromspacerEditor*>(editor.get());e->refreshVisualisation();
        CHECK(e->layoutProblems().isEmpty());
        auto small=button->createComponentSnapshot(button->getLocalBounds(),true,1.f);
        // V4 applies saturation according to keyboard focus, even when not hovered.
        auto rendered=base.withMultipliedSaturation(button->hasKeyboardFocus(true)?1.3f:0.9f);
        if(button->getState()==juce::Button::buttonDown || button->getState()==juce::Button::buttonOver)
            rendered=rendered.contrasting(button->getState()==juce::Button::buttonDown?0.2f:0.05f);
        const auto pixel=small.getPixelAt(8,small.getHeight()/2);
        CHECK(std::abs(pixel.getRed()-rendered.getRed())<=2);
        CHECK(std::abs(pixel.getGreen()-rendered.getGreen())<=2);
        CHECK(std::abs(pixel.getBlue()-rendered.getBlue())<=2);
        int whitePixels=0;
        for(int y=3;y<small.getHeight()-3;++y)for(int x=20;x<small.getWidth()-20;++x) {
            const auto c=small.getPixelAt(x,y);
            if(c.getRed()>230 && c.getGreen()>230 && c.getBlue()>230)++whitePixels;
        }
        CHECK(whitePixels>10);
        auto* surface=button->getParentComponent();
        auto shot=surface->createComponentSnapshot(surface->getLocalBounds(),true,1.f);
        CHECK(shot.getWidth()==660 && shot.getHeight()==660);
        // Verify the actual painted secondary status, including while transport is stopped.
        juce::Image expectedStatus(shot.getFormat(),182,23,true);
        {juce::Graphics g(expectedStatus);g.fillAll(live::chassis);
         live::label(g,expected?"BYPASSED":"STEREO LINKED",{0,0,182,23},13,live::secondary,juce::Justification::centred);}
        int mismatch=0,maxStatusError=0,exactDifferences=0;
        for(int y=0;y<23;++y)for(int x=0;x<182;++x) {
            const auto actual=shot.getPixelAt(x+448,y+541),reference=expectedStatus.getPixelAt(x,y);
            const int error=std::max({std::abs(actual.getRed()-reference.getRed()),
                std::abs(actual.getGreen()-reference.getGreen()),std::abs(actual.getBlue()-reference.getBlue())});
            maxStatusError=std::max(maxStatusError,error);
            if(error>0)++exactDifferences;
            if(error>2)++mismatch; // 2/255 for floating-point glyph coverage at translated origins.
        }
        std::cout<<name<<": status mismatches="<<mismatch<<"; background="<<pixel.toDisplayString(false)<<"; expected="<<rendered.toDisplayString(false)<<'\n';
        CHECK(mismatch==0);
        const auto file=out.getChildFile("Stromspacer-v0.1.1-BYPASS-"+name+".png");file.deleteFile();
        juce::FileOutputStream stream(file);CHECK(stream.openedOk());CHECK(juce::PNGImageFormat().writeImageToStream(shot,stream));
        auto* record=new juce::DynamicObject();record->setProperty("case",name);record->setProperty("enabled",expected);
        record->setProperty("background",base.toDisplayString(false));record->setProperty("text",live::text.toDisplayString(false));
        record->setProperty("renderedBackground",pixel.toDisplayString(false));record->setProperty("whiteTextPixels",whitePixels);
        record->setProperty("secondaryStatus",expected?"BYPASSED":"STEREO LINKED");
        record->setProperty("statusPixelMismatches",mismatch);record->setProperty("maxStatusChannelError",maxStatusError);record->setProperty("exactStatusDifferences",exactDifferences);record->setProperty("nativeDesktopPeer",editor->getPeer()!=nullptr);records.add(juce::var(record));
        std::cout<<name<<": state="<<expected<<"; actual button pixels and secondary status passed\n";
    }
    void timerCallback() override {
        try {
            const auto now=juce::Time::getMillisecondCounter();
            if(now-started>15000)throw std::runtime_error("Editor state test timeout");
            if(changed!=0 && now-changed<350){
                // Offscreen Linux still paints real frames so JUCE's flash/release
                // animation advances through the normal timer/message path.
                auto warm=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.f);
                return;
            }
            switch(phase) {
                case 0:capture("initial-off",false);p.getStateInformation(off);button->triggerClick();break;
                case 1:capture("click-on",true);p.getStateInformation(on);button->triggerClick();break;
                case 2:capture("click-off",false);p.setStateInformation(on.getData(),int(on.getSize()));break;
                case 3:capture("project-load-on",true);p.setStateInformation(off.getData(),int(off.getSize()));break;
                case 4:capture("project-load-off",false);editor.reset();p.setStateInformation(on.getData(),int(on.getSize()));reopen();break;
                case 5:capture("reopen-on",true);editor.reset();p.setStateInformation(off.getData(),int(off.getSize()));reopen();break;
                case 6:capture("reopen-off",false);automate(true);break;
                case 7:capture("automation-on",true);automate(false);break;
                case 8:capture("automation-off",false);automate(true);break;
                case 9:capture("automation-on-again",true);
                    CHECK(out.getChildFile("BYPASS-v0.1.1-results.json").replaceWithText(juce::JSON::toString(juce::var(records))));
                    result=0;stopTimer();juce::MessageManager::getInstance()->stopDispatchLoop();return;
            }
            ++phase;changed=now;
        }catch(const std::exception& e){std::cerr<<e.what()<<'\n';result=1;stopTimer();juce::MessageManager::getInstance()->stopDispatchLoop();}
    }
};
int main(int argc,char** argv) {
    try {juce::ScopedJuceInitialiser_GUI gui;CHECK(argc==2);Suite suite(juce::File(juce::String::fromUTF8(argv[1])));
        juce::MessageManager::getInstance()->runDispatchLoop();return suite.result;
    } catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
