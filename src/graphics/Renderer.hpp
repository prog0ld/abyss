#pragma once
#include "graphics/Framebuffer.hpp"
#include "graphics/Texture.hpp"
#include "world/World.hpp"
#include "world/Entity.hpp"
#include "gameplay/Player.hpp"
#include <vector>

struct ProjectedSprite
{
    size_t index;
    float x;
    float z;
};

struct Renderer
{
    static constexpr int MAX_PORTAL_DEPTH = 16;

    float fov{1.04719755f};
    float nearZ{0.05f};
    std::vector<float> depthBuffer;
    std::vector<std::vector<int>> clipTopPool;
    std::vector<std::vector<int>> clipBotPool;
    std::vector<ProjectedSprite> visibleSprites;

    void render(Framebuffer& fb, const World& world, const TextureManager& textures,
                const std::vector<Entity>& entities, const Player& player);

private:
    void renderSector(Framebuffer& fb, const World& world, const TextureManager& textures, const Player& player,
                      int sectorId, int startCol, int endCol, int depth);

    void renderEntities(Framebuffer& fb, const std::vector<Entity>& entities,
                        const TextureManager& textures, const Player& player);
};
