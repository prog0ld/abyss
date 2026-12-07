#pragma once
#include "math/Vec2.hpp"

enum class EntityType
{
    Keycard,
    Medkit,
    AmmoBox,
    Shotgun,
    MachineGun,
    Crate,
    Enemy,
    Spitter,
    Projectile,
    Spark,
    Console
};

struct Entity
{
    EntityType type{EntityType::Keycard};
    Vec2 position{0.0f, 0.0f};
    float z{0.0f};
    float width{0.8f};
    float height{0.8f};
    int textureId{0};
    bool active{true};

    int hp{100};
    float hitFlashTimer{0.0f};
    float attackCooldown{0.0f};
    float lifeTimer{0.0f};
    Vec2 velocity{0.0f, 0.0f};
    bool alerted{false};
};
