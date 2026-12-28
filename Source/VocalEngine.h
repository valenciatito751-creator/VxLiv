#pragma once
#include <JuceHeader.h>
#include <atomic>

// Real-time-safe starter vocal chain. Parameters are atomics; no file I/O,
// locks, or dynamic allocation are performed in processBlock().
class VocalEngine
{
public:
    void prepare(double sampleRate, int maximumBlockSize, int outputChannels);
    void reset();
    void process(juce::AudioBuffer<float>& buffer, int inputChannels);

    std::atomic<float> inputGain { 1.0f };
    std::atomic<float> outputGain { 0.8f };
    std::atomic<float> thresholdDb { -24.0f };
    std::atomic<float> ratio { 3.0f };
    std::atomic<float> gateThresholdDb { -60.0f };
    std::atomic<float> reverbMix { 0.12f };
    std::atomic<float> delayMix { 0.0f };
    std::atomic<float> delayMs { 260.0f };
    std::atomic<float> lowGainDb { 0.0f };
    std::atomic<float> highGainDb { 0.0f };
    std::atomic<bool> compressorEnabled { true };
    std::atomic<bool> reverbEnabled { true };
    std::atomic<bool> delayEnabled { false };
    std::atomic<bool> gateEnabled { false };
    std::atomic<bool> eqEnabled { true };

private:
    double currentSampleRate = 44100.0;
    juce::dsp::Reverb reverb;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> delay { 192000 };
    juce::dsp::Compressor<float> compressor;
    juce::dsp::IIR::Filter<float> lowPass[2], highPass[2];
    float gateEnvelope[2] { 0.0f, 0.0f };
    float delayFeedback = 0.22f;
};
