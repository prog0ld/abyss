#pragma once
#include "math/Vec2.hpp"

struct Player
{
    Vec2 position{7.0f, 4.0f};
    int currentSector{0};
    float eyeZ{1.6f};
    float angle{1.570796f};
    float moveSpeed{8.0f};
    float mouseSensitivity{0.0025f};

    float walkTimer{0.0f};
    float shootTimer{0.0f};
    float screenShake{0.0f};

    int bullets{36};
    int shells{0};
    int weaponIndex{1}; // 0: Crowbar, 1: Pistol, 2: Super Shotgun, 3: Machine Gun
    bool hasShotgun{false};
    bool hasMachineGun{false};

    int hp{100};
    int maxHp{100};
    bool hasKeycard{false};

    Player() = default;
    Player(const Vec2& pos, float ang, float eyeH = 1.6f, int sector = 0);

    void update(float dt);
};
