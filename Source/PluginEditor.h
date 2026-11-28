#pragma once
#include "PluginProcessor.h"

class OptoValveEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit OptoValveEditor(OptoValveProcessor&);
    void paint(juce::Graphics&) override;
    void paintPanel(juce::Graphics&);
    struct ZoomPanel : juce::Component { std::function<void(juce::Graphics&)> draw; void paint(juce::Graphics& g) override { if(draw)draw(g); } } zoomPanel;
    juce::ComboBox zoomChoice;
    bool zoomReady=false;
    void resized() override;
private:
    class DialLookAndFeel final : public juce::LookAndFeel_V4 {
    public:
        void drawRotarySlider(juce::Graphics&, int, int, int, int, float, float, float, juce::Slider&) override;
    } dialLook;
    struct Knob {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };
    OptoValveProcessor& processor;
    std::array<Knob,9> knobs;
    juce::ComboBox mode, releaseStyle, responseMode;
    juce::ToggleButton lofiSwitch;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> lofiAttachment;
    juce::Label modeLabel, releaseLabel, responseLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> modeAttachment, releaseAttachment, responseAttachment;
    juce::Rectangle<int> meterArea;
    float displayedReduction = 0.0f;
    void timerCallback() override;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(OptoValveEditor)
};
