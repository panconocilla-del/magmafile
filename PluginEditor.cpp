#include "PluginEditor.h"
#include <cmath>

using juce::Colour;

static Colour C (juce::uint32 argb) { return Colour (0xff000000u | argb); }

//==============================================================================
DriveKnob::DriveKnob (juce::RangedAudioParameter& param)
    : image (juce::Image::ARGB, 48, 48, true),
      attachment (param, [this] (float v) { value = v; redraw(); repaint(); }, nullptr)
{
    setMouseCursor (juce::MouseCursor::UpDownResizeCursor);
    attachment.sendInitialUpdate();
}

void DriveKnob::redraw()
{
    image.clear (image.getBounds());
    juce::Graphics g (image);
    const int cx = 24, cy = 24;
    const float a0 = 135.0f, span = 270.0f, pi = juce::MathConstants<float>::pi;

    for (int i = 0; i <= 20; ++i)
    {
        const float a = (a0 + span * i / 20.0f) * pi / 180.0f;
        const bool lit = (float) i / 20.0f <= value && value > 0.0f;
        g.setColour (lit ? (i > 14 ? C (0xffe14a) : i > 7 ? C (0xff7a1a) : C (0xc8321a)) : C (0x3a3050));
        g.fillRect ((int) std::round (cx + std::cos (a) * 21) - 1, (int) std::round (cy + std::sin (a) * 21) - 1, 2, 2);
    }

    for (int y = -15; y <= 15; ++y)
        for (int x = -15; x <= 15; ++x)
        {
            const float d = std::hypot ((float) x, (float) y);
            if (d > 15.0f) continue;
            Colour c = d > 13 ? juce::Colours::black
                     : (x + y < -8 ? C (0x8a7aa8) : x + y > 8 ? C (0x2a2238) : C (0x5b4d78));
            if (d <= 13 && ((x + y) & 1) && d > 9) c = C (0x4a3d66);
            g.setColour (c);
            g.fillRect (cx + x, cy + y, 1, 1);
        }

    const float a = (a0 + span * value) * pi / 180.0f;
    for (int r = 3; r <= 12; ++r)
    {
        g.setColour (r > 9 ? C (0xffe14a) : C (0xff7a1a));
        g.fillRect ((int) std::round (cx + std::cos (a) * r), (int) std::round (cy + std::sin (a) * r), 2, 2);
    }
}

void DriveKnob::paint (juce::Graphics& g)
{
    g.setImageResamplingQuality (juce::Graphics::lowResamplingQuality);
    g.drawImage (image, getLocalBounds().toFloat());
}

void DriveKnob::mouseDown (const juce::MouseEvent&)
{
    startValue = value;
    attachment.beginGesture();
}

void DriveKnob::mouseDrag (const juce::MouseEvent& e)
{
    const float v = juce::jlimit (0.0f, 1.0f, startValue - (float) e.getDistanceFromDragStartY() / 160.0f);
    attachment.setValueAsPartOfGesture (v);
}

void DriveKnob::mouseUp (const juce::MouseEvent&) { attachment.endGesture(); }

void DriveKnob::mouseDoubleClick (const juce::MouseEvent&)
{
    attachment.setValueAsCompleteGesture (0.0f);
}

void DriveKnob::mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails& w)
{
    attachment.setValueAsCompleteGesture (juce::jlimit (0.0f, 1.0f, value + w.deltaY * 0.25f));
}

//==============================================================================
MagmaDriveAudioProcessorEditor::MagmaDriveAudioProcessorEditor (MagmaDriveAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p),
      knob (*p.apvts.getParameter ("drive"))
{
    setSize (608, 640);
    setResizable (false, false);
    sceneBounds = { 16, 48, VolcanoScene::W * scale, VolcanoScene::H * scale };
    addAndMakeVisible (knob);
    startTimerHz (30);
}

void MagmaDriveAudioProcessorEditor::resized()
{
    knob.setBounds ((getWidth() - 144) / 2, sceneBounds.getBottom() + 16, 144, 144);
}

void MagmaDriveAudioProcessorEditor::timerCallback()
{
    const float target = juce::jmin (1.0f, processor.level.load() * 2.5f);
    lvl = lvl * .7f + target * .3f;
    scene.update (processor.apvts.getRawParameterValue ("drive")->load(), lvl);
    repaint();
}

void MagmaDriveAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (C (0x2b2438));
    g.setColour (C (0x554a6e));
    g.drawRect (getLocalBounds(), 4);

    g.setColour (C (0xff7a1a));
    g.setFont (juce::Font (juce::FontOptions ("Courier New", 22.0f, juce::Font::bold)));
    g.drawText ("MAGMA DRIVE", 0, 12, getWidth(), 30, juce::Justification::centred);

    g.setColour (juce::Colours::black);
    g.fillRect (sceneBounds.expanded (4));
    g.setImageResamplingQuality (juce::Graphics::lowResamplingQuality);
    g.drawImage (scene.getImage(), sceneBounds.getX(), sceneBounds.getY(),
                 sceneBounds.getWidth(), sceneBounds.getHeight(),
                 0, 0, VolcanoScene::W, VolcanoScene::H);

    const int pct = (int) std::round (processor.apvts.getRawParameterValue ("drive")->load() * 100.0f);
    g.setColour (C (0xff7a1a));
    g.setFont (juce::Font (juce::FontOptions ("Courier New", 20.0f, juce::Font::bold)));
    g.drawText ("DRIVE " + juce::String (pct) + "%", 0, knob.getBottom() + 4, getWidth(), 28,
                juce::Justification::centred);
}
