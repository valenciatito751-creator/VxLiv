#include "MainComponent.h"

namespace { const juce::Colour bg(0xff080d18), panel(0xff111b2b), cyan(0xff28d7e8), blue(0xff3978ff); }

MainComponent::MainComponent()
{
    setSize(1200, 780);
    setAudioChannels(1, 2);
    addKeyListener(this);
    title.setText("VxLive", juce::dontSendNotification); title.setFont(juce::Font(juce::FontOptions(34.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, juce::Colours::white); addAndMakeVisible(title);
    subtitle.setText("VOCAL PERFORMANCE SUITE  •  TU VOZ, TU ESCENARIO", juce::dontSendNotification);
    subtitle.setColour(juce::Label::textColourId, cyan); addAndMakeVisible(subtitle);
    status.setText("AUDIO ENGINE  •  READY", juce::dontSendNotification); status.setColour(juce::Label::textColourId, juce::Colours::lightgreen); addAndMakeVisible(status);
    inputMeterLabel.setText("INPUT  -∞ dB", juce::dontSendNotification); inputMeterLabel.setColour(juce::Label::textColourId, cyan); addAndMakeVisible(inputMeterLabel);
    auto styleButton = [this](juce::TextButton& b) { addAndMakeVisible(b); b.setColour(juce::TextButton::buttonColourId, panel); b.setColour(juce::TextButton::textColourOffId, cyan); };
    for (auto* b : { &audioButton, &gateButton, &compButton, &reverbButton, &delayButton, &eqButton }) styleButton(*b);
    audioButton.onClick = [this] { showAudioSettings(); };
    gateButton.onClick = [this] { auto v = !engine.gateEnabled.load(); engine.gateEnabled = v; gateButton.setButtonText(v ? "GATE ON" : "GATE OFF"); };
    compButton.onClick = [this] { auto v = !engine.compressorEnabled.load(); engine.compressorEnabled = v; compButton.setButtonText(v ? "COMP ON" : "COMP OFF"); };
    reverbButton.onClick = [this] { auto v = !engine.reverbEnabled.load(); engine.reverbEnabled = v; reverbButton.setButtonText(v ? "REVERB ON" : "REVERB OFF"); };
    delayButton.onClick = [this] { auto v = !engine.delayEnabled.load(); engine.delayEnabled = v; delayButton.setButtonText(v ? "DELAY ON" : "DELAY OFF"); };
    eqButton.onClick = [this] { auto v = !engine.eqEnabled.load(); engine.eqEnabled = v; eqButton.setButtonText(v ? "EQ ON" : "EQ OFF"); };
    addKnob(inputGainSlider,inputGainLabel,"INPUT GAIN",0.0,2.0,1.0,[this](double v){engine.inputGain=v;});
    addKnob(outputGainSlider,outputGainLabel,"MASTER",0.0,1.5,0.8,[this](double v){engine.outputGain=v;});
    addKnob(thresholdSlider,thresholdLabel,"THRESHOLD",-60.0,0.0,-24.0,[this](double v){engine.thresholdDb=v;});
    addKnob(ratioSlider,ratioLabel,"RATIO",1.0,12.0,3.0,[this](double v){engine.ratio=v;});
    addKnob(reverbSlider,reverbLabel,"REVERB MIX",0.0,0.8,0.12,[this](double v){engine.reverbMix=v;});
    addKnob(delaySlider,delayLabel,"DELAY MIX",0.0,0.8,0.0,[this](double v){engine.delayMix=v;});
    addKnob(lowSlider,lowLabel,"LOW SHELF dB",-12.0,12.0,0.0,[this](double v){engine.lowGainDb=v;});
    addKnob(highSlider,highLabel,"HIGH SHELF dB",-12.0,12.0,0.0,[this](double v){engine.highGainDb=v;});
    startTimerHz(20);
}

MainComponent::~MainComponent() { shutdownAudio(); }
void MainComponent::prepareToPlay(int block, double sr) { engine.prepare(sr, block, 2); }
void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& info)
{
    auto* b = info.buffer;
    if (b == nullptr) return;
    const int inCh = getActiveInputChannels().countNumberOfSetBits();
    float peak = 0.0f;
    for (int c = 0; c < b->getNumChannels(); ++c)
        if (c < inCh) peak = juce::jmax(peak, b->getMagnitude(c, info.startSample, info.numSamples));
    inputPeak.store(peak, std::memory_order_relaxed);
    float* channelPointers[2] { nullptr, nullptr };
    const int channelCount = juce::jmin(2, b->getNumChannels());
    for (int c = 0; c < channelCount; ++c)
        channelPointers[c] = b->getWritePointer(c) + info.startSample;
    juce::AudioBuffer<float> view(channelPointers, channelCount, info.numSamples);
    engine.process(view, inCh);
}
void MainComponent::releaseResources() { engine.reset(); }
void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(bg);
    g.setColour(panel); g.fillRoundedRectangle(24, 112, (float)getWidth()-48, 125, 12);
    g.fillRoundedRectangle(24, 252, (float)getWidth()-48, 220, 12);
    g.fillRoundedRectangle(24, 488, (float)getWidth()-48, 230, 12);
    g.setColour(cyan); g.drawRoundedRectangle(24,112,(float)getWidth()-48,125,12,1.2f);
    g.setColour(juce::Colours::white.withAlpha(0.85f)); g.setFont(16.0f);
    g.drawText("QUICK CONTROL", 42, 264, 220, 24, juce::Justification::left);
    g.drawText("VOCAL PROCESSING", 42, 500, 240, 24, juce::Justification::left);
    g.setColour(blue); g.fillRoundedRectangle(42, 190, (float)getWidth()-84, 8, 4);
    g.setColour(cyan); g.fillRoundedRectangle(42, 190, (float)(getWidth()-84)*juce::jlimit(0.0f,1.0f,inputPeak.load()*3.0f), 8, 4);
}
void MainComponent::resized()
{
    auto area = getLocalBounds().reduced(28);
    title.setBounds(area.removeFromTop(42).withWidth(240)); subtitle.setBounds(270, 30, 520, 30);
    audioButton.setBounds(getWidth()-190, 32, 160, 36); status.setBounds(42, 125, 300, 24); inputMeterLabel.setBounds(42, 155, 240, 24);
    gateButton.setBounds(42, 205, 105, 26); compButton.setBounds(155,205,105,26); reverbButton.setBounds(268,205,115,26); delayButton.setBounds(391,205,105,26); eqButton.setBounds(504,205,90,26);
    const int w = (getWidth()-100)/4;
    juce::Slider* sliders[] = { &inputGainSlider,&outputGainSlider,&thresholdSlider,&ratioSlider,&reverbSlider,&delaySlider,&lowSlider,&highSlider };
    juce::Label* labels[] = { &inputGainLabel,&outputGainLabel,&thresholdLabel,&ratioLabel,&reverbLabel,&delayLabel,&lowLabel,&highLabel };
    for (int i=0;i<8;++i) { int row=i/4, col=i%4; int x=42+col*w, y=290+row*112; labels[i]->setBounds(x,y,w-12,20); sliders[i]->setBounds(x,y+22,w-12,78); }
}
void MainComponent::addKnob(juce::Slider& s, juce::Label& l, const juce::String& name, double min, double max, double value, std::function<void(double)> cb)
{
    l.setText(name,juce::dontSendNotification); l.setColour(juce::Label::textColourId,juce::Colours::lightgrey); l.setJustificationType(juce::Justification::centred); addAndMakeVisible(l);
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag); s.setTextBoxStyle(juce::Slider::TextBoxBelow,false,70,18); s.setRange(min,max,0.01); s.setValue(value); s.setColour(juce::Slider::rotarySliderFillColourId,cyan); s.setColour(juce::Slider::thumbColourId,blue); s.onValueChange=[&s,cb]{cb(s.getValue());}; addAndMakeVisible(s);
}
void MainComponent::showAudioSettings()
{
    juce::DialogWindow::LaunchOptions options;
    options.dialogTitle = "VxLive - Audio Device Setup";
    options.dialogBackgroundColour = bg;
    options.content.setOwned(new juce::AudioDeviceSelectorComponent(deviceManager,1,2,1,2,true,true,true,false));
    options.content->setSize(620,460);
    options.launchAsync();
}
void MainComponent::timerCallback()
{
    const float p=inputPeak.load(std::memory_order_relaxed);
    inputMeterLabel.setText("INPUT  " + juce::String(p>0?juce::Decibels::gainToDecibels(p):-100.0f,1) + " dB",juce::dontSendNotification);
    repaint();
}
bool MainComponent::keyPressed(const juce::KeyPress& k, juce::Component*)
{
    if(k.getKeyCode()==juce::KeyPress::F2) { reverbButton.triggerClick(); return true; }
    if(k.getKeyCode()==juce::KeyPress::F3) { delayButton.triggerClick(); return true; }
    if(k.getKeyCode()==juce::KeyPress::F5) { compButton.triggerClick(); return true; }
    if(k.getKeyCode()==juce::KeyPress::F6) { gateButton.triggerClick(); return true; }
    if(k.getKeyCode()==juce::KeyPress::F7) { eqButton.triggerClick(); return true; }
    if(k.getKeyCode()==juce::KeyPress::F10) { status.setText("MIC MUTE: NOT YET IMPLEMENTED",juce::dontSendNotification); return true; }
    return false;
}
