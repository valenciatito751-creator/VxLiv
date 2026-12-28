#pragma once
#include <JuceHeader.h>
#include "VocalEngine.h"

class MainComponent final : public juce::AudioAppComponent,
                            private juce::Timer,
                            private juce::KeyListener
{
public:
    MainComponent();
    ~MainComponent() override;
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    void timerCallback() override;
    bool keyPressed(const juce::KeyPress&, juce::Component*) override;
    void addKnob(juce::Slider&, juce::Label&, const juce::String&, double, double, double,
                 std::function<void(double)>);
    void showAudioSettings();

    VocalEngine engine;
    juce::Label title, subtitle, status, inputMeterLabel;
    juce::TextButton audioButton { "AUDIO SETUP" }, gateButton { "GATE OFF" },
        compButton { "COMP ON" }, reverbButton { "REVERB ON" }, delayButton { "DELAY OFF" },
        eqButton { "EQ ON" };
    juce::Slider inputGainSlider, outputGainSlider, thresholdSlider, ratioSlider,
        reverbSlider, delaySlider, lowSlider, highSlider;
    juce::Label inputGainLabel, outputGainLabel, thresholdLabel, ratioLabel,
        reverbLabel, delayLabel, lowLabel, highLabel;
    juce::AudioDeviceSelectorComponent* deviceSelector = nullptr;
    juce::AudioBuffer<float> workBuffer;
    std::atomic<float> inputPeak { 0.0f };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
