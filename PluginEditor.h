#pragma once
#include "PluginProcessor.h"
#include "VolcanoScene.h"

// Knob pixelado de 48x48 escalado x3. Arrastrar = cambiar, rueda, doble clic = 0.
class DriveKnob : public juce::Component
{
public:
    explicit DriveKnob (juce::RangedAudioParameter& param);
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

private:
    void redraw();
    float value = 0.0f, startValue = 0.0f;
    juce::Image image;
    juce::ParameterAttachment attachment;
};

class MagmaDriveAudioProcessorEditor : public juce::AudioProcessorEditor,
                                       private juce::Timer
{
public:
    explicit MagmaDriveAudioProcessorEditor (MagmaDriveAudioProcessor&);
    ~MagmaDriveAudioProcessorEditor() override { stopTimer(); }

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    MagmaDriveAudioProcessor& processor;
    VolcanoScene scene;
    DriveKnob knob;
    float lvl = 0.0f;

    static constexpr int scale = 3;
    juce::Rectangle<int> sceneBounds;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MagmaDriveAudioProcessorEditor)
};
