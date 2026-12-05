#pragma once
#include "graphics/Framebuffer.hpp"
#include "graphics/Texture.hpp"
#include "world/World.hpp"
#include "world/Entity.hpp"
#include "gameplay/Player.hpp"
#include <vector>

struct Renderer
{
    float fov{1.04719755f};
    float nearZ{0.05f};
    std::vector<float> depthBuffer;

    void render(Framebuffer& fb, const World& world, const TextureManager& textures,
                const std::vector<Entity>& entities, const Player& player);

private:
    void renderSector(Framebuffer& fb, const World& world, const TextureManager& textures, const Player& player,
                      int sectorId, int startCol, int endCol,
                      std::vector<int>& topClip, std::vector<int>& botClip, int depth);

    void renderEntities(Framebuffer& fb, const std::vector<Entity>& entities,
                        const TextureManager& textures, const Player& player);
};
