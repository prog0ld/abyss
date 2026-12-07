#pragma once
#include "world/Sector.hpp"
#include <vector>
#include <cmath>

struct World
{
    static constexpr int MAX_SECTORS = 16;

    std::vector<Sector> sectors;
    int sectorMatrix[MAX_SECTORS][MAX_SECTORS]{};

    void addSector(const Sector& sector)
    {
        sectors.push_back(sector);
    }

    void buildConnectivityMatrix()
    {
        for (int i = 0; i < MAX_SECTORS; ++i)
            for (int j = 0; j < MAX_SECTORS; ++j)
                sectorMatrix[i][j] = 0;

        int n = static_cast<int>(sectors.size());
        if (n > MAX_SECTORS) n = MAX_SECTORS;

        for (int s = 0; s < n; ++s)
        {
            for (const auto& w : sectors[s].walls)
            {
                if (w.portalSector >= 0 && w.portalSector < n)
                    sectorMatrix[s][w.portalSector] = 1;
            }
        }
    }

    bool areConnected(int a, int b) const
    {
        if (a < 0 || b < 0 || a >= MAX_SECTORS || b >= MAX_SECTORS)
            return false;
        return sectorMatrix[a][b] == 1;
    }

    int findSector(const Vec2& pos) const
    {
        for (size_t s = 0; s < sectors.size(); ++s)
        {
            const auto& walls = sectors[s].walls;
            bool inside = true;
            for (const auto& w : walls)
            {
                float cross = (w.p1.x - w.p0.x) * (pos.y - w.p0.y) - (w.p1.y - w.p0.y) * (pos.x - w.p0.x);
                if (cross < 0.0f)
                {
                    inside = false;
                    break;
                }
            }
            if (inside) return static_cast<int>(s);
        }
        return -1;
    }

    float castRay(const Vec2& origin, const Vec2& dir, float maxDist, const std::vector<bool>& sectorBlocked) const
    {
        float bestDist = maxDist;

        for (size_t s = 0; s < sectors.size(); ++s)
        {
            for (const auto& w : sectors[s].walls)
            {
                bool blocks = (w.portalSector < 0);
                if (w.portalSector >= 0 && w.portalSector < static_cast<int>(sectorBlocked.size()))
                {
                    if (sectorBlocked[w.portalSector]) blocks = true;
                }
                if (!blocks) continue;

                float sx = w.p1.x - w.p0.x;
                float sy = w.p1.y - w.p0.y;
                float denom = dir.x * sy - dir.y * sx;
                if (std::abs(denom) < 1e-6f) continue;

                float qx = w.p0.x - origin.x;
                float qy = w.p0.y - origin.y;

                float t = (qx * sy - qy * sx) / denom;
                float u = (qx * dir.y - qy * dir.x) / denom;

                if (t > 0.001f && t < bestDist && u >= 0.0f && u <= 1.0f)
                    bestDist = t;
            }
        }
        return bestDist;
    }
};
