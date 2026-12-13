// Copyright (C) 2026 Stromschlag Audio. AGPL-3.0.
#pragma once
#include "PluginProcessor.h"
#include "LiveSeries.h"
class StromspacerEditor final : public juce::AudioProcessorEditor,private juce::Timer {
public:
    explicit StromspacerEditor(StromspacerProcessor&);
    ~StromspacerEditor() override;
    void resized() override;
    juce::StringArray layoutProblems() const;
    void refreshVisualisation(){timerCallback();}
private:
    StromspacerProcessor& processor;
    live::Look look;
    struct Content final : juce::Component {
        explicit Content(StromspacerEditor& p):owner(p){}
        void paint(juce::Graphics& g) override {owner.paintContent(g);}
        StromspacerEditor& owner;
    } content{*this};
    juce::Slider amount,focus;
    juce::TextButton bypass{"BYPASS"};
    juce::TooltipWindow tips{this,600};
    juce::Image logo;
    std::unique_ptr<juce::Drawable> icon;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> amountAttachment,focusAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment;
    spacer::Frame frame;
    float reduction=0;
    bool sizeReady=false,stale=true;
    juce::uint32 lastFrame=0;
    juce::Rectangle<int> lastUserArea;
    void timerCallback() override;
    int fit(int) const;
    void paintContent(juce::Graphics&);
    void drawSpectrum(juce::Graphics&);
    std::vector<live::Caption> captions() const;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StromspacerEditor)
};
