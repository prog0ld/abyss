#pragma once
#include <raylib.h>
#include <vector>
#include <cstdint>
#include <cmath>
#include <algorithm>

struct SoundFX
{
    Sound shoot{};
    Sound shotgun{};
    Sound door{};
    Sound pickup{};
    Sound hurt{};
    Sound enemyHit{};
    Sound locked{};
    bool ready{false};

    void init()
    {
        InitAudioDevice();
        if (!IsAudioDeviceReady()) return;

        shoot    = makeNoiseSweep(0.14f, 420.0f, 70.0f, 0.7f, 0.35f);
        shotgun  = makeNoiseSweep(0.28f, 210.0f, 38.0f, 0.85f, 0.48f);
        door     = makeNoiseSweep(0.55f, 95.0f,  55.0f, 0.45f, 0.28f);
        pickup   = makeChime(0.18f, 660.0f, 990.0f, 0.30f);
        hurt     = makeNoiseSweep(0.16f, 160.0f, 55.0f, 0.55f, 0.38f);
        enemyHit = makeChime(0.14f, 520.0f, 210.0f, 0.28f);
        locked   = makeChime(0.18f, 190.0f, 140.0f, 0.25f);
        ready = true;
    }

    void shutdown()
    {
        if (!ready) return;
        UnloadSound(shoot);
        UnloadSound(shotgun);
        UnloadSound(door);
        UnloadSound(pickup);
        UnloadSound(hurt);
        UnloadSound(enemyHit);
        UnloadSound(locked);
        CloseAudioDevice();
        ready = false;
    }

    void play(const Sound& s) const
    {
        if (ready) PlaySound(s);
    }

private:
    static Sound buildWave(const std::vector<int16_t>& samples, int sampleRate)
    {
        Wave w{};
        w.frameCount = static_cast<unsigned int>(samples.size());
        w.sampleRate = static_cast<unsigned int>(sampleRate);
        w.sampleSize = 16;
        w.channels = 1;
        w.data = const_cast<int16_t*>(samples.data());
        return LoadSoundFromWave(w);
    }

    static Sound makeNoiseSweep(float duration, float fStart, float fEnd, float noiseMix, float vol)
    {
        const int rate = 22050;
        int count = static_cast<int>(duration * rate);
        std::vector<int16_t> buf(static_cast<size_t>(count));
        uint32_t rng = 123456789u;
        float phase = 0.0f;

        for (int i = 0; i < count; ++i)
        {
            float t = static_cast<float>(i) / static_cast<float>(count);
            float env = (1.0f - t) * (1.0f - t);
            float freq = fStart + (fEnd - fStart) * t;
            phase += 6.2831853f * freq / static_cast<float>(rate);

            rng = rng * 1664525u + 1013904223u;
            float noise = (static_cast<float>(rng & 0xFFFF) / 32768.0f) - 1.0f;
            float tone = std::sin(phase);
            float sample = ((1.0f - noiseMix) * tone + noiseMix * noise) * env * vol;

            buf[static_cast<size_t>(i)] = static_cast<int16_t>(std::clamp(sample, -1.0f, 1.0f) * 32000.0f);
        }
        return buildWave(buf, rate);
    }

    static Sound makeChime(float duration, float f1, float f2, float vol)
    {
        const int rate = 22050;
        int count = static_cast<int>(duration * rate);
        std::vector<int16_t> buf(static_cast<size_t>(count));
        float phase = 0.0f;

        for (int i = 0; i < count; ++i)
        {
            float t = static_cast<float>(i) / static_cast<float>(count);
            float env = 1.0f - t;
            float freq = (t < 0.45f) ? f1 : f2;
            phase += 6.2831853f * freq / static_cast<float>(rate);
            float sample = std::sin(phase) * env * vol;
            buf[static_cast<size_t>(i)] = static_cast<int16_t>(std::clamp(sample, -1.0f, 1.0f) * 32000.0f);
        }
        return buildWave(buf, rate);
    }
};
