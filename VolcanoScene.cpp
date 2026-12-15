#include "VolcanoScene.h"
#include <cmath>

using juce::Colour;
using juce::Graphics;

static Colour C (juce::uint32 argb) { return Colour (0xff000000u | argb); }
static Colour mixc (Colour a, Colour b, float t)
{
    return a.interpolatedWith (b, juce::jlimit (0.0f, 1.0f, t));
}

VolcanoScene::VolcanoScene() : image (juce::Image::ARGB, W, H, true)
{
    auto addT = [this] (int x, int y, float th) { items.push_back ({ true,  x, y, th, 0.0f }); };
    auto addH = [this] (int x, int y, float th) { items.push_back ({ false, x, y, th, 0.0f }); };
    addT (8, 102, .12f);  addH (16, 104, .28f); addT (34, 101, .40f);
    addT (44, 112, .20f); addH (54, 120, .55f); addT (70, 114, .70f);
    addT (184, 102, .18f); addH (166, 104, .35f); addT (152, 101, .48f);
    addT (142, 112, .30f); addH (122, 120, .62f); addT (108, 114, .82f);
    addT (26, 118, .90f); addT (162, 119, .95f);
    std::sort (items.begin(), items.end(), [] (const Item& a, const Item& b) { return a.y < b.y; });

    for (int i = 0; i < 30; ++i)
        stars.push_back ({ rnd.nextInt (W), rnd.nextInt (50) });
}

void VolcanoScene::px (Graphics& g, float x, float y, int w, int h, Colour c)
{
    g.setColour (c);
    g.fillRect ((int) std::round (x), (int) std::round (y), w, h);
}

void VolcanoScene::update (float d, float l)
{
    drive = juce::jlimit (0.0f, 1.0f, d);
    lvl = l;
    ++frame;

    image.clear (image.getBounds());
    Graphics g (image);

    const int sh  = drive > .15f ? (int) std::round ((rnd.nextFloat() - .5f) * drive * (1 + lvl) * 3) : 0;
    const int shy = sh != 0 ? (int) std::round ((rnd.nextFloat() - .5f) * drive * 2) : 0;
    g.setOrigin (sh, shy);

    drawSky (g);
    drawGround (g);
    drawVolcano (g);
    drawItems (g);
    spawnParticles();
    drawParticles (g);

    if (drive > .5f)
    {
        g.setColour (C (0xff3a00).withAlpha ((drive - .5f) * .25f));
        g.fillRect (-4, -4, W + 8, H + 8);
    }
}

void VolcanoScene::drawSky (Graphics& g)
{
    const auto top = mixc (C (0x10123a), C (0x5a0a10), drive);
    const auto bot = mixc (C (0x3a2a6a), C (0xff7a1a), drive * .9f);
    for (int y = 0; y < GY; y += 4)
        px (g, -4, (float) y, W + 8, 4, mixc (top, bot, (float) y / GY));
    if (drive < .7f)
        for (auto& s : stars)
            if (((frame >> 4) + s.x) % 5 != 0) px (g, (float) s.x, (float) s.y, 1, 1, juce::Colours::white);
}

void VolcanoScene::drawGround (Graphics& g)
{
    const float burn = juce::jmin (1.0f, drive * 1.2f);
    for (int y = GY; y < H; ++y)
        for (int x = -4; x < W + 4; ++x)
        {
            const bool d = ((x + y) & 1) != 0;
            px (g, (float) x, (float) y, 1, 1,
                mixc (d ? C (0x2f6a2c) : C (0x285a26), d ? C (0x3a2018) : C (0x2a1610), burn));
        }
}

void VolcanoScene::drawVolcano (Graphics& g)
{
    for (int y = VT; y < GY; ++y)
    {
        const float h = hw ((float) y);
        for (int x = (int) std::round (VX - h); x <= VX + h; ++x)
        {
            const bool d = ((x + y) & 1) != 0;
            const bool edge = x < VX - h + 3;
            const bool ridge = ((x * 7 + y * 3) % 11) == 0;
            px (g, (float) x, (float) y, 1, 1,
                edge ? C (0x7a5440) : ridge ? C (0x2e1a14) : d ? C (0x5a3a2a) : C (0x4a2e22));
        }
    }

    if (drive > .03f)
    {
        const float L = drive * 62.0f;
        const float offs[5] = { -0.75f, -0.4f, -0.1f, 0.3f, 0.65f };
        for (int i = 0; i < 5; ++i)
        {
            const float len = L * (0.6f + 0.4f * std::sin (i * 2.1f + 1.0f));
            for (int y = VT + 2; y < VT + 2 + len && y < GY; ++y)
            {
                const float x = VX + offs[i] * hw ((float) y) + std::sin (y * .3f + i + frame * .05f) * 1.2f;
                const bool f = ((y + frame / 2 + i * 5) % 6) < 3;
                px (g, x, (float) y, 2, 1, f ? C (0xff7a1a) : C (0xffd23a));
            }
        }
    }

    px (g, VX - 5, VT - 1, 11, 2, C (0x2a1410));
    px (g, VX - 4, VT - 1, 9, 1, mixc (C (0x7a2a10), C (0xffe14a), juce::jmin (1.0f, drive * 1.5f)));
}

void VolcanoScene::drawFlame (Graphics& g, int x, int y, int n)
{
    for (int i = 0; i < n; ++i)
    {
        const int h = 2 + ((frame + i * 3) % 4);
        const int fx = x + i * 2 - n;
        px (g, (float) fx, (float) (y - h), 2, h, ((frame + i) % 3) ? C (0xff7a1a) : C (0xc8321a));
        px (g, (float) fx, (float) (y - h + 1), 1, 2, C (0xffe14a));
    }
}

void VolcanoScene::drawTree (Graphics& g, const Item& it)
{
    const float c = it.b;
    px (g, (float) it.x + 3, (float) it.y - 4, 2, 4, mixc (C (0x6a3f1e), C (0x120a08), c));
    for (int r = 0; r < 4; ++r)
        px (g, (float) (it.x + 3 - r - 1), (float) (it.y - 5 - r * 2), 2 * r + 4, 2,
            mixc ((r % 2) ? C (0x1f6b2a) : C (0x2b8a36), C (0x18100c), c));
}

void VolcanoScene::drawHouse (Graphics& g, const Item& it)
{
    const float c = it.b;
    const float x = (float) it.x, y = (float) it.y;
    px (g, x, y - 7, 10, 7, mixc (C (0xd9c08a), C (0x1a1210), c));
    for (int r = 0; r < 4; ++r)
        px (g, x - 1 + r, y - 8 - r, 12 - r * 2, 1, mixc (C (0xb23a24), C (0x0e0806), c));
    px (g, x + 4, y - 4, 2, 4, mixc (C (0x5a3a1e), C (0x0a0605), c));
    px (g, x + 1, y - 5, 2, 2, mixc (C (0xffe14a), C (0x0a0605), juce::jmin (1.0f, c * 1.3f)));
}

void VolcanoScene::drawItems (Graphics& g)
{
    for (auto& it : items)
    {
        const bool on = drive > it.th;
        it.b = juce::jlimit (0.0f, 1.0f, it.b + (on ? .008f : -.0025f));
        if (it.tree) drawTree (g, it); else drawHouse (g, it);

        if (on && it.b > .05f)
            drawFlame (g, it.x + 4, it.y - 8, it.b > .5f ? 3 : 2);
        else if (it.b > .05f && drive > 0.0f)
            px (g, (float) it.x + 3, (float) (it.y - 10 - (frame % 6)), 2, 2, C (0x555555));
    }
}

void VolcanoScene::spawnParticles()
{
    const float n = drive * drive * 3.0f + lvl * drive * 6.0f;
    for (int i = 0; i < (int) std::ceil (n); ++i)
        if (rnd.nextFloat() < .6f)
        {
            const float s = .4f + drive * 1.4f;
            parts.push_back ({ true, VX + (rnd.nextFloat() - .5f) * 6.0f, (float) VT - 1,
                               (rnd.nextFloat() - .5f) * 2.0f * s,
                               -(1.6f + rnd.nextFloat() * 2.4f * (.5f + drive)), 90.0f, 0.0f });
        }
    if (drive > .02f && frame % 3 == 0)
        parts.push_back ({ false, VX + (rnd.nextFloat() - .5f) * 8.0f, (float) VT - 2,
                           (rnd.nextFloat() - .4f) * .3f + drive * .15f,
                           -.4f - rnd.nextFloat() * .4f, 70.0f + rnd.nextFloat() * 40.0f, 100.0f });
}

void VolcanoScene::drawParticles (Graphics& g)
{
    for (auto& p : parts)
    {
        p.x += p.vx; p.y += p.vy; p.l -= 1.0f;
        if (p.bomb)
        {
            p.vy += .07f;
            if (p.y >= GY + ((p.x < 40 || p.x > 152) ? 4 : 0) && p.vy > 0)
            {
                for (auto& it : items)
                    if (std::abs (it.x + 4 - p.x) < 22 && it.b < 1.0f && rnd.nextFloat() < .15f)
                        it.b = juce::jmin (1.0f, it.b + .15f);
                p.l = 0;
            }
        }
    }
    parts.erase (std::remove_if (parts.begin(), parts.end(),
                 [] (const Part& p) { return p.l <= 0 || p.y >= H; }), parts.end());
    if (parts.size() > 260) parts.erase (parts.begin(), parts.begin() + (long) (parts.size() - 260));

    for (auto& p : parts)
    {
        if (p.bomb)
        {
            px (g, p.x, p.y, 2, 2, ((int) p.l % 4 < 2) ? C (0xffd23a) : C (0xff7a1a));
            if (frame % 2) px (g, p.x - p.vx, p.y - p.vy, 1, 1, C (0xc8321a));
        }
        else
        {
            const int c = (int) std::round (70 + (p.l / p.m) * 40);
            px (g, p.x, p.y, 3, 3, Colour::fromRGB ((juce::uint8) c, (juce::uint8) (c - 8), (juce::uint8) (c + 4)));
        }
    }
}
