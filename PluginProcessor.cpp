#include "PluginProcessor.h"
#include "PluginEditor.h"

MagmaDriveAudioProcessor::MagmaDriveAudioProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
    driveParam = apvts.getRawParameterValue ("drive");
}

juce::AudioProcessorValueTreeState::ParameterLayout MagmaDriveAudioProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "drive", 1 }, "Drive",
        juce::NormalisableRange<float> (0.0f, 1.0f), 0.0f));
    return layout;
}

bool MagmaDriveAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet()  == layouts.getMainOutputChannelSet();
}

void MagmaDriveAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    oversampling.initProcessing ((size_t) samplesPerBlock);
    oversampling.reset();
    setLatencySamples (juce::roundToInt (oversampling.getLatencyInSamples()));

    smoothedDrive.reset (sampleRate * 4.0, 0.03);
    smoothedDrive.setCurrentAndTargetValue (driveParam->load());
}

void MagmaDriveAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());

    juce::dsp::AudioBlock<float> block (buffer);
    auto osBlock = oversampling.processSamplesUp (block);

    smoothedDrive.setTargetValue (driveParam->load());
    const auto numCh = osBlock.getNumChannels();
    const auto numS  = osBlock.getNumSamples();

    for (size_t i = 0; i < numS; ++i)
    {
        const float d    = smoothedDrive.getNextValue();
        const float k    = 1.0f + d * d * 60.0f + d * 4.0f;     // dureza de la curva
        const float inG  = 1.0f + d * 3.0f;                     // empuja la señal
        const float outG = 0.763f / (1.0f + d * 1.6f);          // compensación de volumen
        const float norm = 1.0f / std::tanh (k);
        const float mix  = juce::jmin (1.0f, d * 50.0f);        // drive 0 = señal limpia

        for (size_t ch = 0; ch < numCh; ++ch)
        {
            auto* p = osBlock.getChannelPointer (ch);
            const float x   = p[i];
            const float s   = juce::jlimit (-1.0f, 1.0f, x * inG);
            const float wet = std::tanh (k * s) * norm * outG;
            p[i] = x + mix * (wet - x);
        }
    }

    oversampling.processSamplesDown (block);

    // nivel RMS de salida (para animar el volcán)
    float sum = 0.0f;
    const int n = buffer.getNumSamples();
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
        sum += buffer.getRMSLevel (ch, 0, n);
    const float rms = sum / (float) juce::jmax (1, buffer.getNumChannels());
    level.store (rms);
}

juce::AudioProcessorEditor* MagmaDriveAudioProcessor::createEditor()
{
    return new MagmaDriveAudioProcessorEditor (*this);
}

void MagmaDriveAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void MagmaDriveAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MagmaDriveAudioProcessor();
}
