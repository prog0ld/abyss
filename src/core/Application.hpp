#pragma once
#include <raylib.h>
#include <vector>
#include <string>
#include "graphics/Framebuffer.hpp"
#include "graphics/Renderer.hpp"
#include "graphics/Texture.hpp"
#include "audio/SoundFX.hpp"
#include "world/World.hpp"
#include "world/Door.hpp"
#include "world/Entity.hpp"
#include "gameplay/Player.hpp"

enum class GameState
{
    Title,
    Playing,
    Won,
    Dead
};

struct Application
{
    static constexpr int WIN_WIDTH  = 1280;
    static constexpr int WIN_HEIGHT = 720;
    static constexpr int FB_WIDTH   = 480;
    static constexpr int FB_HEIGHT  = 270;

    Framebuffer framebuffer{FB_WIDTH, FB_HEIGHT};
    Texture2D texture{};
    TextureManager textures;
    SoundFX sfx;
    Renderer renderer;
    World world;
    std::vector<Door> doors;
    std::vector<Entity> entities;
    Player player{Vec2{7.0f, 4.0f}, 1.57f, 1.6f, 0};

    GameState state{GameState::Title};
    std::string promptText;
    std::string statusMessage;
    float statusMessageTimer{0.0f};
    float damageFlashTimer{0.0f};
    float hitMarkerTimer{0.0f};
    float elapsedTime{0.0f};
    float prevWalkSin{0.0f};
    int kills{0};
    int totalEnemies{0};
    bool isInitialized{false};

    void init();
    void run();
    void update(float dt);
    void render();
    void shutdown();

private:
    void setupWorld();
    std::vector<bool> getBlockedSectors() const;
    void resolveCollisions(Vec2& pos, int sectorId, float radius, const std::vector<bool>& blocked);
    float castRayWithCrates(const Vec2& origin, const Vec2& dir, float maxDist, const std::vector<bool>& blocked) const;
    void fireRay(float rayAngle, int damage, float maxDist, float knockback, const std::vector<bool>& blocked);
    void handleShooting(const std::vector<bool>& blocked);
    void updateEntities(float dt, const std::vector<bool>& blocked);
    void drawWeaponHUD();
    void drawGameHUD();
    void drawMinimap();
    void drawTitleOverlay();
    void drawEndOverlay();
};
