// Copyright (C) 2026 Stromschlag Audio. AGPL-3.0.
#include "PluginEditor.h"
#include <BinaryData.h>
namespace {
const juce::Rectangle<float> plot{76,215,500,151};
float spectrumY(float d){return plot.getBottom()-juce::jlimit(0.f,1.f,(d+90)/90)*plot.getHeight();}
float reductionY(float d){return plot.getY()+juce::jlimit(0.f,1.f,-d/12)*plot.getHeight();}
}
StromspacerEditor::StromspacerEditor(StromspacerProcessor& p):AudioProcessorEditor(p),processor(p) {
    frame.background.fill(-120);frame.sidechain.fill(-120);frame.amplitudes.fill(1);
    setLookAndFeel(&look);addAndMakeVisible(content);
    logo=juce::ImageCache::getFromMemory(BinaryData::stromschlaglogo_png,BinaryData::stromschlaglogo_pngSize);
    // JUCE's SVG reader has no CSS currentColor context. Resolve it in memory
    // while keeping the original pinned Lucide resource unmodified.
    const auto svg=juce::String::fromUTF8(BinaryData::audiolines_svg,BinaryData::audiolines_svgSize).replace("currentColor","#E0AA5A");
    icon=juce::Drawable::createFromImageData(svg.toRawUTF8(),size_t(svg.getNumBytesAsUTF8()));
    auto setup=[this](juce::Slider& s,const char* name,const char* tip,double reset) {
        content.addAndMakeVisible(s);s.setName(name);s.setTooltip(juce::String::fromUTF8(tip));
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setRotaryParameters(juce::MathConstants<float>::pi*1.25f,juce::MathConstants<float>::pi*2.75f,true);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow,false,140,34);
        s.setTextValueSuffix(" %");s.setDoubleClickReturnValue(true,reset);
    };
    setup(amount,"Amount","Intensität der spektralen Absenkung. 0 % ist neutral. Doppelklick: 40 %.",40);
    setup(focus,"Focus","0 %: spiegelbildlich. 100 %: tatsächliche Stimme, Sprachgewichtung und Konkurrenz zum Hintergrund. Doppelklick: 65 %.",65);
    amountAttachment=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters,"spacer.amount",amount);
    focusAttachment=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters,"spacer.focus",focus);
    content.addAndMakeVisible(bypass);bypass.setClickingTogglesState(true);
    bypass.setComponentID("spacer.bypass");
    bypass.setColour(juce::TextButton::buttonOnColourId,live::selected);
    bypass.setColour(juce::TextButton::buttonColourId,live::control);
    bypass.setColour(juce::TextButton::textColourOnId,live::text);
    bypass.setColour(juce::TextButton::textColourOffId,live::text);bypass.setTooltip(juce::String::fromUTF8("Vollständiger Bypass mit kurzer weicher Überblendung zum unveränderten Signal."));
    bypassAttachment=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,"spacer.bypass",bypass);
    setResizable(true,true);setResizeLimits(495,495,1320,1320);getConstrainer()->setFixedAspectRatio(1);
    const int side=fit(processor.editorSide());setSize(side,side);sizeReady=true;processor.rememberEditorSide(side);
    spacer::Frame unused;while(p.engine.monitor.pop(unused)){}
    p.engine.monitor.enabled.store(true);startTimerHz(30);
}
StromspacerEditor::~StromspacerEditor(){stopTimer();processor.engine.monitor.enabled.store(false);setLookAndFeel(nullptr);}
int StromspacerEditor::fit(int side) const {
    if(const auto* screen=juce::Desktop::getInstance().getDisplays().getDisplayForRect(getScreenBounds()))
        return live::EditorGeometry::fitToScreen(side,screen->userArea.getWidth(),screen->userArea.getHeight());
    return live::EditorGeometry::limit(side);
}
void StromspacerEditor::resized() {
    const float s=float(std::min(getWidth(),getHeight()))/660;
    content.setBounds(0,0,660,660);content.setTransform(juce::AffineTransform::scale(s));
    amount.setBounds(24,458,192,132);focus.setBounds(230,458,192,132);bypass.setBounds(480,596,146,30);
    if(sizeReady)processor.rememberEditorSide(std::min(getWidth(),getHeight()));
}
void StromspacerEditor::timerCallback() {
    if(getPeer()!=nullptr)if(const auto* screen=juce::Desktop::getInstance().getDisplays().getDisplayForRect(getScreenBounds())) {
        if(screen->userArea!=lastUserArea){lastUserArea=screen->userArea;const int n=fit(getWidth());if(n<getWidth())setSize(n,n);}
    }
    if(processor.editorSide()!=getWidth()){const int n=fit(processor.editorSide());setSize(n,n);processor.rememberEditorSide(n);}
    spacer::Frame next;bool received=false;
    while(processor.engine.monitor.pop(next)){frame=next;received=true;}
    if(received)lastFrame=juce::Time::getMillisecondCounter();
    stale=!received && juce::Time::getMillisecondCounter()-lastFrame>300;
    reduction=0;
    for(int j=0;j<160;++j)reduction=std::max(reduction,float(-spacer::Engine::responseDb(frame,25*std::pow(800.0,double(j)/159))));
    content.repaint();
}
void StromspacerEditor::drawSpectrum(juce::Graphics& g) {
    live::panel(g,{24,144,612,277});
    g.saveState();g.reduceClipRegion(plot.expanded(1).toNearestInt());
    g.setColour(live::line.withAlpha(0.5f));
    for(int i=0;i<5;++i){const float x=plot.getX()+plot.getWidth()*float(i)/4;g.drawVerticalLine(int(x),plot.getY(),plot.getBottom());}
    for(int i=0;i<4;++i){const float y=plot.getY()+plot.getHeight()*float(i)/3;g.drawHorizontalLine(int(y),plot.getX(),plot.getRight());}
    auto spectrum=[&](const std::array<float,spacer::bands>& values,juce::Colour colour) {
        juce::Path line;
        for(int b=0;b<spacer::bands;++b){const float x=plot.getX()+plot.getWidth()*float(b)/(spacer::bands-1),y=spectrumY(values[b]);if(b==0)line.startNewSubPath(x,y);else line.lineTo(x,y);}
        auto fill=line;fill.lineTo(plot.getRight(),plot.getBottom());fill.lineTo(plot.getX(),plot.getBottom());fill.closeSubPath();
        g.setColour(colour.withAlpha(0.09f));g.fillPath(fill);g.setColour(colour.withAlpha(0.85f));g.strokePath(line,juce::PathStrokeType(1.7f));
    };
    spectrum(frame.background,live::input);spectrum(frame.sidechain,live::signal);
    juce::Path eq;
    const double top=std::min(16000.0,frame.sampleRate*0.42);
    for(int j=0;j<160;++j) {
        const float x=plot.getX()+plot.getWidth()*float(j)/159;
        const float y=reductionY(float(spacer::Engine::responseDb(frame,65*std::pow(top/65.0,double(j)/159))));
        if(j==0)eq.startNewSubPath(x,y);else eq.lineTo(x,y);
    }
    g.setColour(live::gold);g.strokePath(eq,juce::PathStrokeType(2));g.restoreState();
}
std::vector<live::Caption> StromspacerEditor::captions() const {
    using namespace live;constexpr int centre=juce::Justification::centred,right=juce::Justification::centredRight;
    const auto bus=stale?juce::String("DISPLAY HOLD"):frame.bus?juce::String::fromUTF8(frame.signal?"SIDECHAIN · SIGNAL":"SIDECHAIN · SILENT"):juce::String::fromUTF8("SIDECHAIN · BUS OFF");
    const auto speech=(!stale && frame.activity>0.15f)?"SPEECH ACTIVE*":"SPEECH PAUSE*";
    std::vector<Caption> out{
        {"STROMSPACER",{163,35,295,65},38,text,juce::Justification::centredLeft,true,FontRole::productTitle},
        {"INTELLIGENT DIALOGUE UNMASKING",{126,101,510,24},14,gold},
        {"SPECTRAL UNMASKING",{42,155,350,25},14,secondary,juce::Justification::centredLeft,true},
        {"BACKGROUND",{76,185,130,22},13,live::input},
        {"SIDECHAIN",{253,185,120,22},13,live::signal},
        {"APPLIED EQ",{451,185,126,22},13,gold,right},
        {"dBFS",{30,208,42,19},12.5f,secondary,centre},
        {"dB",{590,208,39,19},12.5f,gold,centre},
        {"−30",{30,255,42,20},13,secondary,centre},
        {"−60",{30,305,42,20},13,secondary,centre},
        {"−90",{30,346,42,20},13,secondary,centre},
        {"−4",{590,255,39,20},13,gold,centre},
        {"−8",{590,305,39,20},13,gold,centre},
        {"−12",{590,346,39,20},13,gold,centre},
        {bus,{42,394,300,21},13,frame.signal?live::signal:secondary},
        {speech,{382,394,236,21},13,(!stale && frame.activity>0.15f)?live::signal:secondary,right},
        {"AMOUNT",{24,433,192,25},15,text,centre,true},
        {"FOCUS",{230,433,192,25},15,text,centre,true},
        {"MAX EQ CUT",{449,445,180,25},14,secondary,centre,true},
        {juce::String(reduction,1)+" dB",{447,481,183,48},32,gold,centre,true},
        {bypass.getToggleState()?"BYPASSED":"STEREO LINKED",{448,541,182,23},13,secondary,centre},
        {"* Level / spectrum estimate",{30,598,320,26},12.5f,secondary},
        {"LIVE SERIES",{24,635,140,22},12.5f,gold,juce::Justification::centredLeft,true},
        {"v0.1.1 DEV",{232,635,190,22},12.5f,secondary,centre},
        {"VST3",{523,635,100,22},13,secondary,right}
    };
    const double top=std::min(16000.0,frame.sampleRate*0.42);
    for(int j=0;j<5;++j){const double f=65*std::pow(top/65.0,double(j)/4);out.emplace_back(f>=1000?juce::String(f/1000,1)+"k":juce::String(int(std::round(f))),juce::Rectangle<int>(54+125*j,373,44,20),12.5f,secondary,centre);}
    const auto badge=ZeroLatencyBadge::captions({466,35.5f,170,64});out.insert(out.end(),badge.begin(),badge.end());
    return out;
}
void StromspacerEditor::paintContent(juce::Graphics& g) {
    g.fillAll(live::chassis);g.setGradientFill(juce::ColourGradient(juce::Colour(0xff222830),0,0,live::chassis,0,132,false));g.fillRect(0,0,660,132);
    g.setColour(live::line);g.drawHorizontalLine(131,24,636);g.drawImageWithin(logo,24,25,85,85,juce::RectanglePlacement::centred);
    if(icon)icon->drawWithin(g,{126,52.5f,30,30},juce::RectanglePlacement::centred,1);
    live::ZeroLatencyBadge::paintFrame(g,{466,35.5f,170,64});drawSpectrum(g);
    g.setColour(live::line);g.drawVerticalLine(435,439,579);g.drawHorizontalLine(591,24,636);g.drawHorizontalLine(631,24,636);
    for(const auto& c:captions())live::label(g,c);
}
juce::StringArray StromspacerEditor::layoutProblems() const {
    juce::StringArray issues;const auto labels=captions();
    for(size_t i=0;i<labels.size();++i) {
        const auto& c=labels[i];
        if(!content.getLocalBounds().contains(c.bounds))issues.add("Outside: "+c.text);
        if(juce::GlyphArrangement::getStringWidth(live::captionFont(c),c.text)>float(c.bounds.getWidth())+1)issues.add("Truncated: "+c.text);
        if(c.size>float(c.bounds.getHeight()))issues.add("Height: "+c.text);
        for(size_t j=i+1;j<labels.size();++j)if(c.bounds.intersects(labels[j].bounds))issues.add("Overlap: "+c.text+" / "+labels[j].text);
    }
    for(const auto* a:{static_cast<const juce::Component*>(&amount),static_cast<const juce::Component*>(&focus),static_cast<const juce::Component*>(&bypass)}) {
        if(!content.getLocalBounds().contains(a->getBounds()))issues.add("Control outside");
        for(const auto& c:labels)if(c.bounds.intersects(a->getBounds()))issues.add("Control/label overlap: "+c.text);
    }
    return issues;
}
