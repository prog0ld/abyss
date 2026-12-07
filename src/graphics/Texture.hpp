#pragma once
#include <vector>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include "graphics/Framebuffer.hpp"

struct WallTexture
{
    int width{64};
    int height{64};
    std::vector<uint32_t> pixels;

    WallTexture() : pixels(64 * 64, Framebuffer::rgba(128, 128, 128)) {}
    WallTexture(int w, int h) : width(w), height(h), pixels(w * h, Framebuffer::rgba(128, 128, 128, 0)) {}

    uint32_t sample(float u, float v) const
    {
        u = u - std::floor(u);
        v = v - std::floor(v);
        int tx = std::clamp(static_cast<int>(u * width), 0, width - 1);
        int ty = std::clamp(static_cast<int>(v * height), 0, height - 1);
        return pixels[ty * width + tx];
    }

    uint32_t sampleClamped(float u, float v) const
    {
        int tx = std::clamp(static_cast<int>(u * width), 0, width - 1);
        int ty = std::clamp(static_cast<int>(v * height), 0, height - 1);
        return pixels[ty * width + tx];
    }
};

struct TextureManager
{
    std::vector<WallTexture> textures;
    std::vector<WallTexture> sprites;

    void init()
    {
        textures.resize(4);

        WallTexture& t0 = textures[0];
        for (int y = 0; y < 64; ++y)
        {
            for (int x = 0; x < 64; ++x)
            {
                uint8_t base = 110;
                if (x < 2 || y < 2) base = 145;
                else if (x >= 62 || y >= 62) base = 75;
                if (x == 31 || y == 31) base = 65;
                if ((x == 6 || x == 57) && (y == 6 || y == 57)) base = 210;
                t0.pixels[y * 64 + x] = Framebuffer::rgba(base, base + 8, base + 15);
            }
        }

        WallTexture& t1 = textures[1];
        for (int y = 0; y < 64; ++y)
        {
            for (int x = 0; x < 64; ++x)
            {
                int stripe = ((x + y) / 8) % 2;
                t1.pixels[y * 64 + x] = (stripe == 0)
                    ? Framebuffer::rgba(210, 185, 40)
                    : Framebuffer::rgba(45, 45, 45);
            }
        }

        WallTexture& t2 = textures[2];
        for (int y = 0; y < 64; ++y)
        {
            for (int x = 0; x < 64; ++x)
            {
                int row = y / 16;
                int shift = (row % 2) * 16;
                int col = (x + shift) % 32;
                uint8_t tone = (y % 16 == 0 || col == 0) ? 40 : (110 + ((x * 3 + y * 7) % 20));
                t2.pixels[y * 64 + x] = Framebuffer::rgba(tone + 5, tone, tone - 5);
            }
        }

        // Texture 3: Dark Containment / Server Rack Panels with LEDs
        WallTexture& t3 = textures[3];
        for (int y = 0; y < 64; ++y)
        {
            for (int x = 0; x < 64; ++x)
            {
                uint8_t r = 38, g = 44, b = 52;
                if (x % 16 == 0 || y % 16 == 0) { r = 22; g = 25; b = 30; }
                else if (y % 8 == 3 && x % 16 >= 3 && x % 16 <= 12) { r = 24; g = 28; b = 34; }
                if (y % 16 == 5 && x % 16 == 4) { r = 40; g = 230; b = 120; }
                if (y % 16 == 5 && x % 16 == 7) { r = 230; g = 60; b = 60; }
                t3.pixels[y * 64 + x] = Framebuffer::rgba(r, g, b);
            }
        }

        initSprites();
    }

private:
    void initSprites()
    {
        sprites.assign(9, WallTexture(32, 32));

        // Sprite 0: Blue Security Keycard
        WallTexture& card = sprites[0];
        for (int y = 10; y <= 23; ++y)
        {
            for (int x = 5; x <= 26; ++x)
            {
                uint32_t c = Framebuffer::rgba(30, 150, 255);
                if (y == 10 || y == 23 || x == 5 || x == 26) c = Framebuffer::rgba(170, 230, 255);
                else if (y >= 13 && y <= 15) c = Framebuffer::rgba(15, 40, 80);
                else if (x >= 8 && x <= 12 && y >= 17 && y <= 20) c = Framebuffer::rgba(240, 200, 60);
                card.pixels[y * 32 + x] = c;
            }
        }

        // Sprite 1: Medkit (white box + red cross)
        WallTexture& med = sprites[1];
        for (int y = 10; y <= 29; ++y)
        {
            for (int x = 5; x <= 26; ++x)
            {
                uint32_t c = Framebuffer::rgba(225, 230, 235);
                if (y == 10 || y == 29 || x == 5 || x == 26) c = Framebuffer::rgba(120, 130, 140);
                bool crossV = (x >= 14 && x <= 17 && y >= 14 && y <= 25);
                bool crossH = (y >= 18 && y <= 21 && x >= 10 && x <= 21);
                if (crossV || crossH) c = Framebuffer::rgba(220, 35, 35);
                med.pixels[y * 32 + x] = c;
            }
        }
        for (int x = 12; x <= 19; ++x)
        {
            med.pixels[8 * 32 + x] = Framebuffer::rgba(90, 95, 100);
            med.pixels[9 * 32 + x] = Framebuffer::rgba(90, 95, 100);
        }

        // Sprite 2: Ammo Box (olive crate + brass band)
        WallTexture& ammo = sprites[2];
        for (int y = 12; y <= 29; ++y)
        {
            for (int x = 6; x <= 25; ++x)
            {
                uint32_t c = Framebuffer::rgba(75, 95, 55);
                if (y == 12 || y == 29 || x == 6 || x == 25) c = Framebuffer::rgba(45, 55, 35);
                else if (y == 17 || y == 18) c = Framebuffer::rgba(215, 180, 50);
                else if (x >= 13 && x <= 18 && y >= 21 && y <= 26) c = Framebuffer::rgba(195, 160, 45);
                ammo.pixels[y * 32 + x] = c;
            }
        }

        // Sprite 3: Lab Anomaly Creature (alien torso/head with glowing yellow eyes)
        WallTexture& enemy = sprites[3];
        for (int y = 2; y < 31; ++y)
        {
            for (int x = 4; x < 28; ++x)
            {
                float nx = (x - 15.5f) / 10.0f;
                float nyHead = (y - 9.0f) / 6.5f;
                float nyBody = (y - 20.0f) / 9.0f;

                bool inHead = (nx * nx * 1.4f + nyHead * nyHead) <= 1.0f;
                bool inBody = (nx * nx * 1.1f + nyBody * nyBody) <= 1.0f;
                bool inLegs = (y >= 24 && ((x >= 8 && x <= 12) || (x >= 19 && x <= 23)));
                bool inArms = (y >= 13 && y <= 22 && (x <= 7 || x >= 24) && ((x - 15.5f) * (x - 15.5f) < 130.0f));

                if (!inHead && !inBody && !inLegs && !inArms) continue;

                uint32_t c = Framebuffer::rgba(135, 40, 55);
                if (inHead) c = Framebuffer::rgba(165, 55, 65);
                if (nx * nx + nyBody * nyBody < 0.35f) c = Framebuffer::rgba(95, 25, 40);
                if (y >= 7 && y <= 9 && ((x >= 11 && x <= 13) || (x >= 18 && x <= 20)))
                    c = Framebuffer::rgba(255, 235, 40);
                if (y == 12 && x >= 12 && x <= 19 && (x % 2 == 0))
                    c = Framebuffer::rgba(235, 225, 210);

                enemy.pixels[y * 32 + x] = c;
            }
        }

        // Sprite 4: Reactor Purge Console (tall metallic terminal with cyan CRT screen)
        WallTexture& console = sprites[4];
        for (int y = 4; y <= 31; ++y)
        {
            for (int x = 6; x <= 25; ++x)
            {
                uint32_t c = Framebuffer::rgba(65, 75, 88);
                if (x == 6 || x == 25 || y == 4) c = Framebuffer::rgba(110, 125, 140);
                if (x >= 9 && x <= 22 && y >= 7 && y <= 16)
                {
                    c = Framebuffer::rgba(20, 190, 220);
                    if (y == 9 || y == 12 || y == 14) c = Framebuffer::rgba(140, 245, 255);
                }
                if (y == 20 && x >= 10 && x <= 13) c = Framebuffer::rgba(255, 60, 60);
                if (y == 20 && x >= 18 && x <= 21) c = Framebuffer::rgba(60, 255, 110);
                console.pixels[y * 32 + x] = c;
            }
        }

        // Sprite 5: Alpha Plasma Spitter (bioluminescent green/violet alien)
        WallTexture& spitter = sprites[5];
        for (int y = 1; y < 31; ++y)
        {
            for (int x = 3; x < 29; ++x)
            {
                float nx = (x - 15.5f) / 11.0f;
                float nyHead = (y - 8.5f) / 6.5f;
                float nyBody = (y - 19.5f) / 9.5f;

                bool inHead = (nx * nx * 1.2f + nyHead * nyHead) <= 1.0f;
                bool inBody = (nx * nx * 1.05f + nyBody * nyBody) <= 1.0f;
                bool inLegs = (y >= 24 && ((x >= 7 && x <= 11) || (x >= 20 && x <= 24)));
                bool inSpikes = (y <= 5 && ((x >= 10 && x <= 12) || (x >= 19 && x <= 21)));

                if (!inHead && !inBody && !inLegs && !inSpikes) continue;

                uint32_t c = Framebuffer::rgba(55, 130, 85);
                if (inHead) c = Framebuffer::rgba(75, 165, 100);
                if (inSpikes) c = Framebuffer::rgba(140, 235, 90);
                if (nx * nx + nyBody * nyBody < 0.35f) c = Framebuffer::rgba(95, 55, 135);
                if (y >= 6 && y <= 8 && ((x >= 10 && x <= 13) || (x >= 18 && x <= 21)))
                    c = Framebuffer::rgba(140, 255, 60);
                if (y >= 11 && y <= 13 && x >= 13 && x <= 18)
                    c = Framebuffer::rgba(200, 255, 120);

                spitter.pixels[y * 32 + x] = c;
            }
        }

        // Sprite 6: Glowing Plasma Bolt Projectile
        WallTexture& bolt = sprites[6];
        for (int y = 6; y <= 25; ++y)
        {
            for (int x = 6; x <= 25; ++x)
            {
                float dx = x - 15.5f;
                float dy = y - 15.5f;
                float d2 = dx * dx + dy * dy;
                if (d2 <= 16.0f) bolt.pixels[y * 32 + x] = Framebuffer::rgba(235, 255, 190);
                else if (d2 <= 42.0f) bolt.pixels[y * 32 + x] = Framebuffer::rgba(90, 255, 80);
                else if (d2 <= 80.0f) bolt.pixels[y * 32 + x] = Framebuffer::rgba(30, 160, 50);
            }
        }

        // Sprite 7: Combat Shotgun Pickup
        WallTexture& sg = sprites[7];
        for (int x = 3; x <= 28; ++x)
        {
            for (int y = 13; y <= 17; ++y)
                sg.pixels[y * 32 + x] = (y <= 15) ? Framebuffer::rgba(95, 105, 115) : Framebuffer::rgba(55, 60, 68);
        }
        for (int x = 11; x <= 20; ++x)
        {
            for (int y = 17; y <= 19; ++y)
                sg.pixels[y * 32 + x] = Framebuffer::rgba(140, 85, 45);
        }
        for (int x = 2; x <= 9; ++x)
        {
            for (int y = 17; y <= 21; ++y)
                sg.pixels[y * 32 + x] = Framebuffer::rgba(115, 65, 35);
        }

        // Sprite 8: Bullet Impact Spark
        WallTexture& spk = sprites[8];
        for (int y = 6; y <= 25; ++y)
        {
            for (int x = 6; x <= 25; ++x)
            {
                int adx = std::abs(x - 15);
                int ady = std::abs(y - 15);
                if (adx <= 2 && ady <= 2) spk.pixels[y * 32 + x] = Framebuffer::rgba(255, 255, 230);
                else if ((adx <= 1 || ady <= 1 || adx == ady) && (adx + ady <= 10))
                    spk.pixels[y * 32 + x] = Framebuffer::rgba(255, 195, 50);
            }
        }
    }
};
