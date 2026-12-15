#pragma once
#include <juce_graphics/juce_graphics.h>
#include <juce_core/juce_core.h>
#include <vector>

// Escena pixelada 192x128: volcán, lava, partículas, árboles y casas que se queman.
class VolcanoScene
{
public:
    static constexpr int W = 192, H = 128, GY = 100, VX = 96, VT = 40;

    VolcanoScene();
    void update (float drive, float level);
    const juce::Image& getImage() const { return image; }

private:
    struct Item { bool tree; int x, y; float th, b; };
    struct Part { bool bomb; float x, y, vx, vy, l, m; };

    void px (juce::Graphics&, float x, float y, int w, int h, juce::Colour c);
    void drawSky (juce::Graphics&);
    void drawGround (juce::Graphics&);
    void drawVolcano (juce::Graphics&);
    void drawItems (juce::Graphics&);
    void drawFlame (juce::Graphics&, int x, int y, int n);
    void drawTree (juce::Graphics&, const Item&);
    void drawHouse (juce::Graphics&, const Item&);
    void spawnParticles();
    void drawParticles (juce::Graphics&);
    static float hw (float y) { return 4.0f + (y - VT) * 0.93f; }

    juce::Image image;
    juce::Random rnd;
    std::vector<Item> items;
    std::vector<Part> parts;
    std::vector<juce::Point<int>> stars;
    float drive = 0.0f, lvl = 0.0f;
    int frame = 0;
};
