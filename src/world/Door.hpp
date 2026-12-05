#pragma once
#include "math/Vec2.hpp"
#include <algorithm>
#include <string>

struct Door
{
    int sectorId{-1};
    Vec2 center{0.0f, 0.0f};
    float minCeil{0.0f};
    float maxCeil{2.8f};
    float currentCeil{0.0f};
    float speed{2.0f};
    bool isOpening{false};
    bool isOpen{false};
    bool requiresKeycard{false};
    std::string label{"DOOR"};

    Door() = default;
    Door(int secId, const Vec2& pos, float minC, float maxC, float spd = 2.0f,
         bool needKey = false, const std::string& name = "DOOR")
        : sectorId(secId), center(pos), minCeil(minC), maxCeil(maxC),
          currentCeil(minC), speed(spd), requiresKeycard(needKey), label(name)
    {
    }

    void open()
    {
        if (!isOpen)
            isOpening = true;
    }

    void update(float dt)
    {
        if (isOpening && !isOpen)
        {
            currentCeil += speed * dt;
            if (currentCeil >= maxCeil)
            {
                currentCeil = maxCeil;
                isOpening = false;
                isOpen = true;
            }
        }
    }
};
