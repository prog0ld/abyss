#pragma once
#include "world/Wall.hpp"
#include <vector>
#include <cstdint>

struct Sector
{
    float floorHeight{0.0f};
    float ceilingHeight{3.0f};
    float lightR{0.85f};
    float lightG{0.85f};
    float lightB{0.85f};
    int floorTexId{4};
    int ceilTexId{2};
    uint32_t floorColor{0xFF2A2A2A};
    uint32_t ceilingColor{0xFF1A1A1A};
    std::vector<Wall> walls;

    Sector() = default;
    Sector(float floorH, float ceilH, uint32_t floorCol, uint32_t ceilCol,
           float lr = 0.85f, float lg = 0.85f, float lb = 0.85f,
           int fTex = 4, int cTex = 2)
        : floorHeight(floorH), ceilingHeight(ceilH),
          lightR(lr), lightG(lg), lightB(lb),
          floorTexId(fTex), ceilTexId(cTex),
          floorColor(floorCol), ceilingColor(ceilCol) {}

    void addWall(const Vec2& p0, const Vec2& p1, int portal = -1, int tex = 0, uint32_t color = 0xFF808080)
    {
        walls.emplace_back(p0, p1, portal, tex, color);
    }
};
