#include "VocalEngine.h"

void VocalEngine::prepare(double sr, int maximumBlockSize, int outputChannels)
{
    currentSampleRate = sr > 0.0 ? sr : 44100.0;
    juce::dsp::ProcessSpec spec { currentSampleRate, (juce::uint32) maximumBlockSize,
                                  (juce::uint32) juce::jlimit(1, 2, outputChannels) };
    reverb.prepare(spec);
    delay.prepare(spec);
    delay.setMaximumDelayInSamples((int) (currentSampleRate * 1.5));
    delay.setDelay((float) (currentSampleRate * 0.26));
    compressor.prepare(spec);
    compressor.setAttack(8.0f);
    compressor.setRelease(90.0f);
    compressor.setThreshold(-24.0f);
    compressor.setRatio(3.0f);
    reset();
}

void VocalEngine::reset()
{
    reverb.reset(); delay.reset(); compressor.reset();
    for (int c = 0; c < 2; ++c) { lowPass[c].reset(); highPass[c].reset(); gateEnvelope[c] = 0.0f; }
}

void VocalEngine::process(juce::AudioBuffer<float>& buffer, int inputChannels)
{
    const int channels = buffer.getNumChannels();
    const int samples = buffer.getNumSamples();
    const float inGain = inputGain.load(std::memory_order_relaxed);
    const float outGain = outputGain.load(std::memory_order_relaxed);
    const bool gateOn = gateEnabled.load(std::memory_order_relaxed);
    const float gateDb = gateThresholdDb.load(std::memory_order_relaxed);
    const float gateLinear = juce::Decibels::decibelsToGain(gateDb);

    for (int c = 0; c < channels; ++c)
    {
        auto* data = buffer.getWritePointer(c);
        for (int n = 0; n < samples; ++n)
        {
            float x = inputChannels > 0 ? buffer.getReadPointer(juce::jmin(c, inputChannels - 1))[n] * inGain : 0.0f;
            if (gateOn)
            {
                const float magnitude = std::abs(x);
                gateEnvelope[c] = magnitude > gateEnvelope[c] ? magnitude : gateEnvelope[c] * 0.9992f;
                if (gateEnvelope[c] < gateLinear) x = 0.0f;
            }
            data[n] = x;
        }
    }

    if (eqEnabled.load(std::memory_order_relaxed))
    {
        const auto low = juce::dsp::IIR::Coefficients<float>::makeLowShelf(currentSampleRate, 120.0, 0.7071f,
            juce::Decibels::decibelsToGain(lowGainDb.load(std::memory_order_relaxed)));
        const auto high = juce::dsp::IIR::Coefficients<float>::makeHighShelf(currentSampleRate, 6500.0, 0.7071f,
            juce::Decibels::decibelsToGain(highGainDb.load(std::memory_order_relaxed)));
        for (int c = 0; c < channels && c < 2; ++c)
        {
            lowPass[c].coefficients = low;
            highPass[c].coefficients = high;
            auto* p = buffer.getWritePointer(c);
            for (int n = 0; n < samples; ++n) p[n] = highPass[c].processSample(lowPass[c].processSample(p[n]));
        }
    }

    if (compressorEnabled.load(std::memory_order_relaxed))
    {
        compressor.setThreshold(thresholdDb.load(std::memory_order_relaxed));
        compressor.setRatio(ratio.load(std::memory_order_relaxed));
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> context(block);
        compressor.process(context);
    }

    if (reverbEnabled.load(std::memory_order_relaxed) && reverbMix.load(std::memory_order_relaxed) > 0.0001f)
    {
        juce::dsp::Reverb::Parameters p;
        p.roomSize = 0.55f; p.damping = 0.45f; p.wetLevel = reverbMix.load(std::memory_order_relaxed);
        p.dryLevel = 1.0f - p.wetLevel; p.width = 1.0f;
        reverb.setParameters(p);
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> context(block);
        reverb.process(context);
    }

    if (delayEnabled.load(std::memory_order_relaxed) && channels > 0)
    {
        const float mix = juce::jlimit(0.0f, 0.8f, delayMix.load(std::memory_order_relaxed));
        const float dSamples = juce::jlimit(1.0f, (float) (currentSampleRate * 1.5),
            currentSampleRate * delayMs.load(std::memory_order_relaxed) / 1000.0f);
        delay.setDelay(dSamples);
        for (int n = 0; n < samples; ++n)
            for (int c = 0; c < channels; ++c)
            {
                const float dry = buffer.getSample(c, n);
                const float wet = delay.popSample(c);
                delay.pushSample(c, dry + wet * delayFeedback);
                buffer.setSample(c, n, dry * (1.0f - mix) + wet * mix);
            }
    }

    buffer.applyGain(outGain);
}
