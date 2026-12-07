#include "graphics/Renderer.hpp"
#include <cmath>
#include <algorithm>

static inline int safeClamp(int val, int lo, int hi)
{
    if (hi < lo) return lo;
    return std::clamp(val, lo, hi);
}

static inline uint32_t shadeRGBA_RGB(uint8_t r, uint8_t g, uint8_t b, float sr, float sg, float sb)
{
    int rr = std::clamp(static_cast<int>(r * sr), 0, 255);
    int gg = std::clamp(static_cast<int>(g * sg), 0, 255);
    int bb = std::clamp(static_cast<int>(b * sb), 0, 255);
    return Framebuffer::rgba(static_cast<uint8_t>(rr), static_cast<uint8_t>(gg), static_cast<uint8_t>(bb));
}

static inline void computeLight(float z, const Sector& sector, float muzzleBoost, float& sr, float& sg, float& sb)
{
    float fog = std::clamp(1.0f - (z / 36.0f), 0.14f, 1.0f);
    float mb = (muzzleBoost > 0.0f && z < 11.0f) ? muzzleBoost * (1.0f - z / 11.0f) : 0.0f;
    sr = fog * sector.lightR + mb;
    sg = fog * sector.lightG + mb * 0.8f;
    sb = fog * sector.lightB + mb * 0.4f;
}

static void drawTexturedSpan(Framebuffer& fb, std::vector<float>& depthBuffer,
                             const WallTexture& tex, int col, int yTop, int yBot,
                             int wallTop, float wallHeightScreen, float u, float z,
                             float sr, float sg, float sb)
{
    if (yTop > yBot) return;
    for (int y = yTop; y <= yBot; ++y)
    {
        float v = static_cast<float>(y - wallTop) / wallHeightScreen;
        uint32_t texel = tex.sample(u, v);

        size_t idx = static_cast<size_t>(y * fb.width + col);
        fb.pixels[idx] = shadeRGBA_RGB(
            static_cast<uint8_t>(texel & 0xFF),
            static_cast<uint8_t>((texel >> 8) & 0xFF),
            static_cast<uint8_t>((texel >> 16) & 0xFF),
            sr, sg, sb);
        depthBuffer[idx] = z;
    }
}

void Renderer::render(Framebuffer& fb, const World& world, const TextureManager& textures,
                      const std::vector<Entity>& entities, const Player& player)
{
    fb.clear(10, 12, 16);
    depthBuffer.assign(static_cast<size_t>(fb.width * fb.height), 1e9f);

    if (clipTopPool.size() != static_cast<size_t>(MAX_PORTAL_DEPTH + 2))
    {
        clipTopPool.assign(MAX_PORTAL_DEPTH + 2, std::vector<int>(fb.width, 0));
        clipBotPool.assign(MAX_PORTAL_DEPTH + 2, std::vector<int>(fb.width, fb.height - 1));
    }
    else if (!clipTopPool.empty() && static_cast<int>(clipTopPool[0].size()) != fb.width)
    {
        for (auto& v : clipTopPool) v.resize(fb.width);
        for (auto& v : clipBotPool) v.resize(fb.width);
    }

    std::fill(clipTopPool[0].begin(), clipTopPool[0].end(), 0);
    std::fill(clipBotPool[0].begin(), clipBotPool[0].end(), fb.height - 1);

    int startSector = player.currentSector;
    if (startSector < 0 || startSector >= static_cast<int>(world.sectors.size()))
        startSector = 0;

    renderSector(fb, world, textures, player, startSector, 0, fb.width - 1, 0);
    renderEntities(fb, entities, textures, player);
}

void Renderer::renderSector(Framebuffer& fb, const World& world, const TextureManager& textures, const Player& player,
                            int sectorId, int startCol, int endCol, int depth)
{
    if (depth > MAX_PORTAL_DEPTH || startCol > endCol)
        return;

    const Sector& sector = world.sectors[sectorId];
    std::vector<int>& topClip = clipTopPool[depth];
    std::vector<int>& botClip = clipBotPool[depth];
    std::vector<int>& nextTop = clipTopPool[depth + 1];
    std::vector<int>& nextBot = clipBotPool[depth + 1];

    float cosA = std::cos(player.angle);
    float sinA = std::sin(player.angle);
    float halfW = fb.width * 0.5f;
    float shakeY = (player.screenShake > 0.0f) ? std::sin(player.shootTimer * 90.0f) * player.screenShake : 0.0f;
    float halfH = fb.height * 0.5f + shakeY;
    float focalLen = halfW / std::tan(fov * 0.5f);

    float muzzleBoost = (player.shootTimer > 0.04f && player.weaponIndex > 0)
                      ? std::min(1.0f, player.shootTimer * 4.5f) * 0.65f
                      : 0.0f;

    int fTexIdx = std::clamp(sector.floorTexId, 0, static_cast<int>(textures.textures.size()) - 1);
    int cTexIdx = std::clamp(sector.ceilTexId, 0, static_cast<int>(textures.textures.size()) - 1);
    const WallTexture& floorTex = textures.textures[fTexIdx];
    const WallTexture& ceilTex  = textures.textures[cTexIdx];

    for (const auto& wall : sector.walls)
    {
        float dx0 = wall.p0.x - player.position.x;
        float dy0 = wall.p0.y - player.position.y;
        float dx1 = wall.p1.x - player.position.x;
        float dy1 = wall.p1.y - player.position.y;

        float z0 = dx0 * cosA + dy0 * sinA;
        float x0 = -dx0 * sinA + dy0 * cosA;
        float z1 = dx1 * cosA + dy1 * sinA;
        float x1 = -dx1 * sinA + dy1 * cosA;

        if (z0 <= nearZ && z1 <= nearZ)
            continue;

        float wallLen = (wall.p1 - wall.p0).length();
        float u0 = 0.0f;
        float u1 = wallLen * 0.5f;

        if (z0 < nearZ)
        {
            float t = (nearZ - z0) / (z1 - z0);
            z0 = nearZ;
            x0 = x0 + t * (x1 - x0);
            u0 = u0 + t * (u1 - u0);
        }
        else if (z1 < nearZ)
        {
            float t = (nearZ - z1) / (z0 - z1);
            z1 = nearZ;
            x1 = x1 + t * (x0 - x1);
            u1 = u1 + t * (u0 - u1);
        }

        float sx0 = halfW + (x0 * focalLen) / z0;
        float sx1 = halfW + (x1 * focalLen) / z1;

        if (sx0 >= sx1)
            continue;

        int wallStart = std::max(startCol, static_cast<int>(std::ceil(sx0)));
        int wallEnd   = std::min(endCol,   static_cast<int>(std::floor(sx1)));
        if (wallStart > wallEnd)
            continue;

        float eyeCeil  = player.eyeZ - sector.ceilingHeight;
        float eyeFloor = player.eyeZ - sector.floorHeight;

        float sy0_ceil  = halfH + (eyeCeil  * focalLen) / z0;
        float sy0_floor = halfH + (eyeFloor * focalLen) / z0;
        float sy1_ceil  = halfH + (eyeCeil  * focalLen) / z1;
        float sy1_floor = halfH + (eyeFloor * focalLen) / z1;

        float n_sy0_ceil  = sy0_ceil;
        float n_sy0_floor = sy0_floor;
        float n_sy1_ceil  = sy1_ceil;
        float n_sy1_floor = sy1_floor;

        bool isPortal = (wall.portalSector >= 0 && wall.portalSector < static_cast<int>(world.sectors.size()));
        if (isPortal)
        {
            const Sector& neighbor = world.sectors[wall.portalSector];
            float nEyeCeil  = player.eyeZ - neighbor.ceilingHeight;
            float nEyeFloor = player.eyeZ - neighbor.floorHeight;

            n_sy0_ceil  = halfH + (nEyeCeil  * focalLen) / z0;
            n_sy0_floor = halfH + (nEyeFloor * focalLen) / z0;
            n_sy1_ceil  = halfH + (nEyeCeil  * focalLen) / z1;
            n_sy1_floor = halfH + (nEyeFloor * focalLen) / z1;
        }

        float invSpan = 1.0f / (sx1 - sx0);
        int texIndex = std::clamp(wall.textureId, 0, static_cast<int>(textures.textures.size()) - 1);
        const WallTexture& tex = textures.textures[texIndex];

        for (int col = wallStart; col <= wallEnd; ++col)
        {
            int curTop = topClip[col];
            int curBot = botClip[col];
            if (curTop > curBot)
            {
                if (isPortal)
                {
                    nextTop[col] = fb.height;
                    nextBot[col] = -1;
                }
                continue;
            }

            float t = (col - sx0) * invSpan;
            float invZ = (1.0f - t) / z0 + t / z1;
            float z = 1.0f / invZ;
            float u = ((1.0f - t) * (u0 / z0) + t * (u1 / z1)) / invZ;

            int cTop = static_cast<int>(std::ceil((1.0f - t) * sy0_ceil  + t * sy1_ceil));
            int cBot = static_cast<int>(std::floor((1.0f - t) * sy0_floor + t * sy1_floor));

            float colRatio = (static_cast<float>(col) - halfW) / focalLen;
            float rayDirX = cosA - colRatio * sinA;
            float rayDirY = sinA + colRatio * cosA;

            for (int y = curTop; y < std::min(cTop, curBot + 1); ++y)
            {
                size_t idx = static_cast<size_t>(y * fb.width + col);
                float denom = static_cast<float>(y) - halfH;
                if (denom < -0.5f && eyeCeil < 0.0f)
                {
                    float zc = (eyeCeil * focalLen) / denom;
                    uint32_t texel = ceilTex.sample((player.position.x + zc * rayDirX) * 0.4f,
                                                    (player.position.y + zc * rayDirY) * 0.4f);
                    float sr, sg, sb;
                    computeLight(zc, sector, muzzleBoost, sr, sg, sb);
                    fb.pixels[idx] = shadeRGBA_RGB(
                        static_cast<uint8_t>(texel & 0xFF),
                        static_cast<uint8_t>((texel >> 8) & 0xFF),
                        static_cast<uint8_t>((texel >> 16) & 0xFF),
                        sr, sg, sb);
                    depthBuffer[idx] = zc;
                }
                else
                {
                    fb.pixels[idx] = sector.ceilingColor;
                }
            }

            for (int y = std::max(cBot + 1, curTop); y <= curBot; ++y)
            {
                size_t idx = static_cast<size_t>(y * fb.width + col);
                float denom = static_cast<float>(y) - halfH;
                if (denom > 0.5f && eyeFloor > 0.0f)
                {
                    float zf = (eyeFloor * focalLen) / denom;
                    uint32_t texel = floorTex.sample((player.position.x + zf * rayDirX) * 0.5f,
                                                     (player.position.y + zf * rayDirY) * 0.5f);
                    float sr, sg, sb;
                    computeLight(zf, sector, muzzleBoost, sr, sg, sb);
                    fb.pixels[idx] = shadeRGBA_RGB(
                        static_cast<uint8_t>(texel & 0xFF),
                        static_cast<uint8_t>((texel >> 8) & 0xFF),
                        static_cast<uint8_t>((texel >> 16) & 0xFF),
                        sr, sg, sb);
                    depthBuffer[idx] = zf;
                }
                else
                {
                    fb.pixels[idx] = sector.floorColor;
                }
            }

            float sr, sg, sb;
            computeLight(z, sector, muzzleBoost, sr, sg, sb);

            float wallHeightScreen = static_cast<float>(cBot - cTop);
            if (wallHeightScreen < 1.0f) wallHeightScreen = 1.0f;

            if (!isPortal)
            {
                int drawTop = safeClamp(cTop, curTop, curBot);
                int drawBot = safeClamp(cBot, curTop, curBot);
                drawTexturedSpan(fb, depthBuffer, tex, col, drawTop, drawBot, cTop, wallHeightScreen, u, z, sr, sg, sb);
                topClip[col] = fb.height;
            }
            else
            {
                int ncTop = static_cast<int>(std::ceil((1.0f - t) * n_sy0_ceil  + t * n_sy1_ceil));
                int ncBot = static_cast<int>(std::floor((1.0f - t) * n_sy0_floor + t * n_sy1_floor));

                int stepTop = safeClamp(cTop, curTop, curBot);
                int stepCeilBot = safeClamp(ncTop - 1, curTop, curBot);
                drawTexturedSpan(fb, depthBuffer, tex, col, stepTop, stepCeilBot, cTop, wallHeightScreen, u, z, sr, sg, sb);

                int stepFloorTop = safeClamp(ncBot + 1, curTop, curBot);
                int stepBot = safeClamp(cBot, curTop, curBot);
                drawTexturedSpan(fb, depthBuffer, tex, col, stepFloorTop, stepBot, cTop, wallHeightScreen, u, z, sr, sg, sb);

                nextTop[col] = safeClamp(std::max(cTop, ncTop), curTop, curBot);
                nextBot[col] = safeClamp(std::min(cBot, ncBot), curTop, curBot);
            }
        }

        if (isPortal)
        {
            renderSector(fb, world, textures, player, wall.portalSector, wallStart, wallEnd, depth + 1);
            for (int col = wallStart; col <= wallEnd; ++col)
                topClip[col] = nextTop[col];
        }
    }
}

void Renderer::renderEntities(Framebuffer& fb, const std::vector<Entity>& entities,
                              const TextureManager& textures, const Player& player)
{
    if (textures.sprites.empty()) return;

    float cosA = std::cos(player.angle);
    float sinA = std::sin(player.angle);
    float halfW = fb.width * 0.5f;
    float shakeY = (player.screenShake > 0.0f) ? std::sin(player.shootTimer * 90.0f) * player.screenShake : 0.0f;
    float halfH = fb.height * 0.5f + shakeY;
    float focalLen = halfW / std::tan(fov * 0.5f);

    visibleSprites.clear();
    for (size_t i = 0; i < entities.size(); ++i)
    {
        const Entity& e = entities[i];
        if (!e.active) continue;

        float dx = e.position.x - player.position.x;
        float dy = e.position.y - player.position.y;

        float z = dx * cosA + dy * sinA;
        float x = -dx * sinA + dy * cosA;
        if (z <= 0.2f) continue;

        visibleSprites.push_back({i, x, z});
    }

    std::sort(visibleSprites.begin(), visibleSprites.end(), [](const ProjectedSprite& a, const ProjectedSprite& b) {
        return a.z > b.z;
    });

    for (const auto& ps : visibleSprites)
    {
        const Entity& e = entities[ps.index];
        int texIdx = std::clamp(e.textureId, 0, static_cast<int>(textures.sprites.size()) - 1);
        const WallTexture& tex = textures.sprites[texIdx];

        float sx = halfW + (ps.x * focalLen) / ps.z;
        float sprW = (e.width * focalLen) / ps.z;
        float yBotF = halfH + ((player.eyeZ - e.z) * focalLen) / ps.z;
        float yTopF = halfH + ((player.eyeZ - (e.z + e.height)) * focalLen) / ps.z;
        float sprH = yBotF - yTopF;

        if (sprW < 1.0f || sprH < 1.0f) continue;

        float leftX = sx - sprW * 0.5f;
        int startX = std::max(0, static_cast<int>(std::ceil(leftX)));
        int endX = std::min(fb.width - 1, static_cast<int>(std::floor(sx + sprW * 0.5f)));
        int startY = std::max(0, static_cast<int>(std::ceil(yTopF)));
        int endY = std::min(fb.height - 1, static_cast<int>(std::floor(yBotF)));

        bool selfLit = (e.type == EntityType::Projectile || e.type == EntityType::Spark ||
                        e.type == EntityType::Keycard || e.type == EntityType::Console);
        float shade = selfLit ? 1.0f : std::clamp(1.0f - (ps.z / 36.0f), 0.2f, 1.0f);

        for (int col = startX; col <= endX; ++col)
        {
            float u = (static_cast<float>(col) - leftX) / sprW;
            for (int y = startY; y <= endY; ++y)
            {
                size_t idx = static_cast<size_t>(y * fb.width + col);
                if (ps.z >= depthBuffer[idx]) continue;

                float v = (static_cast<float>(y) - yTopF) / sprH;
                uint32_t texel = tex.sampleClamped(u, v);
                uint8_t a = static_cast<uint8_t>((texel >> 24) & 0xFF);
                if (a == 0) continue;

                uint8_t r = static_cast<uint8_t>((texel & 0xFF) * shade);
                uint8_t g = static_cast<uint8_t>(((texel >> 8) & 0xFF) * shade);
                uint8_t b = static_cast<uint8_t>(((texel >> 16) & 0xFF) * shade);

                if (e.hitFlashTimer > 0.0f)
                {
                    r = 255;
                    g = static_cast<uint8_t>(std::min(255, g + 140));
                    b = static_cast<uint8_t>(std::min(255, b + 140));
                }

                fb.pixels[idx] = Framebuffer::rgba(r, g, b);
                depthBuffer[idx] = ps.z;
            }
        }
    }
}
