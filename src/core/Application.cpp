#include "core/Application.hpp"
#include <cmath>
#include <algorithm>
#include <cstdio>

void Application::setupWorld()
{
    world.sectors.clear();
    doors.clear();
    entities.clear();

    // Sector 0: Central Laboratory (24x24m)
    Sector lab(0.0f, 3.6f, Framebuffer::rgba(35, 38, 44), Framebuffer::rgba(22, 24, 28), 0.92f);
    lab.addWall(Vec2{0.0f, 0.0f},   Vec2{9.0f, 0.0f},  -1, 0);
    lab.addWall(Vec2{9.0f, 0.0f},   Vec2{15.0f, 0.0f},  7, 1);
    lab.addWall(Vec2{15.0f, 0.0f},  Vec2{24.0f, 0.0f}, -1, 0);
    lab.addWall(Vec2{24.0f, 0.0f},  Vec2{24.0f, 9.0f}, -1, 0);
    lab.addWall(Vec2{24.0f, 9.0f},  Vec2{24.0f, 15.0f}, 4, 1);
    lab.addWall(Vec2{24.0f, 15.0f}, Vec2{24.0f, 24.0f},-1, 0);
    lab.addWall(Vec2{24.0f, 24.0f}, Vec2{14.0f, 24.0f},-1, 0);
    lab.addWall(Vec2{14.0f, 24.0f}, Vec2{10.0f, 24.0f}, 1, 1);
    lab.addWall(Vec2{10.0f, 24.0f}, Vec2{0.0f, 24.0f}, -1, 0);
    lab.addWall(Vec2{0.0f, 24.0f},  Vec2{0.0f, 15.0f}, -1, 0);
    lab.addWall(Vec2{0.0f, 15.0f},  Vec2{0.0f, 9.0f},   5, 1);
    lab.addWall(Vec2{0.0f, 9.0f},   Vec2{0.0f, 0.0f},  -1, 0);
    world.addSector(lab);

    // Sector 1: Maintenance Hallway (4x21m)
    Sector hall(0.4f, 2.8f, Framebuffer::rgba(45, 38, 35), Framebuffer::rgba(28, 22, 20), 0.78f);
    hall.addWall(Vec2{10.0f, 24.0f}, Vec2{14.0f, 24.0f},  0, 1);
    hall.addWall(Vec2{14.0f, 24.0f}, Vec2{14.0f, 45.0f}, -1, 2);
    hall.addWall(Vec2{14.0f, 45.0f}, Vec2{10.0f, 45.0f},  6, 1);
    hall.addWall(Vec2{10.0f, 45.0f}, Vec2{10.0f, 24.0f}, -1, 2);
    world.addSector(hall);

    // Sector 2: Reactor Generator Core (28x24m)
    Sector reactor(0.0f, 6.0f, Framebuffer::rgba(25, 32, 40), Framebuffer::rgba(15, 18, 24), 0.76f);
    reactor.addWall(Vec2{10.0f, 46.0f}, Vec2{14.0f, 46.0f},  6, 1);
    reactor.addWall(Vec2{14.0f, 46.0f}, Vec2{26.0f, 46.0f}, -1, 0);
    reactor.addWall(Vec2{26.0f, 46.0f}, Vec2{26.0f, 54.0f}, -1, 2);
    reactor.addWall(Vec2{26.0f, 54.0f}, Vec2{26.0f, 62.0f},  9, 1);
    reactor.addWall(Vec2{26.0f, 62.0f}, Vec2{26.0f, 70.0f}, -1, 2);
    reactor.addWall(Vec2{26.0f, 70.0f}, Vec2{-2.0f, 70.0f}, -1, 3);
    reactor.addWall(Vec2{-2.0f, 70.0f}, Vec2{-2.0f, 46.0f}, -1, 2);
    reactor.addWall(Vec2{-2.0f, 46.0f}, Vec2{10.0f, 46.0f}, -1, 0);
    world.addSector(reactor);

    // Sector 3: Security & Control Room (13x16m)
    Sector security(0.0f, 3.0f, Framebuffer::rgba(30, 35, 30), Framebuffer::rgba(20, 24, 20), 0.85f);
    security.addWall(Vec2{-1.0f, 9.0f},   Vec2{-1.0f, 15.0f},  5, 1);
    security.addWall(Vec2{-1.0f, 15.0f},  Vec2{-1.0f, 20.0f}, -1, 0);
    security.addWall(Vec2{-1.0f, 20.0f},  Vec2{-14.0f, 20.0f},-1, 0);
    security.addWall(Vec2{-14.0f, 20.0f}, Vec2{-14.0f, 15.0f},-1, 3);
    security.addWall(Vec2{-14.0f, 15.0f}, Vec2{-14.0f, 9.0f}, 10, 1);
    security.addWall(Vec2{-14.0f, 9.0f},  Vec2{-14.0f, 4.0f}, -1, 3);
    security.addWall(Vec2{-14.0f, 4.0f},  Vec2{-1.0f, 4.0f},  -1, 0);
    security.addWall(Vec2{-1.0f, 4.0f},   Vec2{-1.0f, 9.0f},  -1, 0);
    world.addSector(security);

    // Sector 4: Storage Warehouse (16x16m)
    Sector storage(-0.3f, 3.8f, Framebuffer::rgba(40, 36, 32), Framebuffer::rgba(24, 22, 20), 0.80f);
    storage.addWall(Vec2{24.0f, 15.0f}, Vec2{24.0f, 9.0f},   0, 1);
    storage.addWall(Vec2{24.0f, 9.0f},  Vec2{24.0f, 4.0f},  -1, 2);
    storage.addWall(Vec2{24.0f, 4.0f},  Vec2{40.0f, 4.0f},  -1, 2);
    storage.addWall(Vec2{40.0f, 4.0f},  Vec2{40.0f, 9.0f},  -1, 2);
    storage.addWall(Vec2{40.0f, 9.0f},  Vec2{40.0f, 15.0f},  8, 1);
    storage.addWall(Vec2{40.0f, 15.0f}, Vec2{40.0f, 20.0f}, -1, 2);
    storage.addWall(Vec2{40.0f, 20.0f}, Vec2{24.0f, 20.0f}, -1, 2);
    storage.addWall(Vec2{24.0f, 20.0f}, Vec2{24.0f, 15.0f}, -1, 2);
    world.addSector(storage);

    // Sector 5: Security Doorway
    Sector secDoor(0.0f, 0.0f, Framebuffer::rgba(30, 30, 35), Framebuffer::rgba(20, 20, 25), 0.85f);
    secDoor.addWall(Vec2{0.0f, 9.0f},   Vec2{0.0f, 15.0f},   0, 1);
    secDoor.addWall(Vec2{0.0f, 15.0f},  Vec2{-1.0f, 15.0f}, -1, 0);
    secDoor.addWall(Vec2{-1.0f, 15.0f}, Vec2{-1.0f, 9.0f},  3, 1);
    secDoor.addWall(Vec2{-1.0f, 9.0f},  Vec2{0.0f, 9.0f},   -1, 0);
    world.addSector(secDoor);

    // Sector 6: Reactor Airlock
    Sector reactDoor(0.4f, 0.4f, Framebuffer::rgba(35, 28, 28), Framebuffer::rgba(25, 20, 20), 0.78f);
    reactDoor.addWall(Vec2{10.0f, 45.0f}, Vec2{14.0f, 45.0f},  1, 1);
    reactDoor.addWall(Vec2{14.0f, 45.0f}, Vec2{14.0f, 46.0f}, -1, 0);
    reactDoor.addWall(Vec2{14.0f, 46.0f}, Vec2{10.0f, 46.0f},  2, 1);
    reactDoor.addWall(Vec2{10.0f, 46.0f}, Vec2{10.0f, 45.0f}, -1, 0);
    world.addSector(reactDoor);

    // Sector 7: Bio-Containment Wing (South, 20x18m)
    Sector bio(-0.2f, 3.4f, Framebuffer::rgba(24, 34, 28), Framebuffer::rgba(14, 20, 16), 0.65f);
    bio.addWall(Vec2{2.0f, -18.0f},  Vec2{22.0f, -18.0f}, -1, 3);
    bio.addWall(Vec2{22.0f, -18.0f}, Vec2{22.0f, 0.0f},   -1, 2);
    bio.addWall(Vec2{22.0f, 0.0f},   Vec2{15.0f, 0.0f},   -1, 0);
    bio.addWall(Vec2{15.0f, 0.0f},   Vec2{9.0f, 0.0f},     0, 1);
    bio.addWall(Vec2{9.0f, 0.0f},    Vec2{2.0f, 0.0f},    -1, 0);
    bio.addWall(Vec2{2.0f, 0.0f},    Vec2{2.0f, -18.0f},  -1, 2);
    world.addSector(bio);

    // Sector 8: Loading Bay / Armory (East, 12x16m)
    Sector bay(-0.3f, 4.2f, Framebuffer::rgba(36, 34, 30), Framebuffer::rgba(20, 18, 16), 0.72f);
    bay.addWall(Vec2{40.0f, 15.0f}, Vec2{40.0f, 9.0f},   4, 1);
    bay.addWall(Vec2{40.0f, 9.0f},  Vec2{40.0f, 4.0f},  -1, 2);
    bay.addWall(Vec2{40.0f, 4.0f},  Vec2{52.0f, 4.0f},  -1, 0);
    bay.addWall(Vec2{52.0f, 4.0f},  Vec2{52.0f, 20.0f}, -1, 3);
    bay.addWall(Vec2{52.0f, 20.0f}, Vec2{40.0f, 20.0f}, -1, 0);
    bay.addWall(Vec2{40.0f, 20.0f}, Vec2{40.0f, 15.0f}, -1, 2);
    world.addSector(bay);

    // Sector 9: Coolant Chamber (North-East off Reactor, 10x16m)
    Sector coolant(-0.4f, 5.0f, Framebuffer::rgba(20, 30, 38), Framebuffer::rgba(12, 16, 22), 0.62f);
    coolant.addWall(Vec2{26.0f, 50.0f}, Vec2{36.0f, 50.0f}, -1, 2);
    coolant.addWall(Vec2{36.0f, 50.0f}, Vec2{36.0f, 66.0f}, -1, 3);
    coolant.addWall(Vec2{36.0f, 66.0f}, Vec2{26.0f, 66.0f}, -1, 2);
    coolant.addWall(Vec2{26.0f, 66.0f}, Vec2{26.0f, 62.0f}, -1, 0);
    coolant.addWall(Vec2{26.0f, 62.0f}, Vec2{26.0f, 54.0f},  2, 1);
    coolant.addWall(Vec2{26.0f, 54.0f}, Vec2{26.0f, 50.0f}, -1, 0);
    world.addSector(coolant);

    // Sector 10: Server Vault (Far West off Security, 10x12m)
    Sector vault(0.2f, 2.9f, Framebuffer::rgba(24, 28, 36), Framebuffer::rgba(14, 16, 22), 0.68f);
    vault.addWall(Vec2{-24.0f, 6.0f},  Vec2{-14.0f, 6.0f},  -1, 3);
    vault.addWall(Vec2{-14.0f, 6.0f},  Vec2{-14.0f, 9.0f},  -1, 3);
    vault.addWall(Vec2{-14.0f, 9.0f},  Vec2{-14.0f, 15.0f},  3, 1);
    vault.addWall(Vec2{-14.0f, 15.0f}, Vec2{-14.0f, 18.0f}, -1, 3);
    vault.addWall(Vec2{-14.0f, 18.0f}, Vec2{-24.0f, 18.0f}, -1, 3);
    vault.addWall(Vec2{-24.0f, 18.0f}, Vec2{-24.0f, 6.0f},  -1, 3);
    world.addSector(vault);

    doors.emplace_back(5, Vec2{-0.5f, 12.0f}, 0.0f, 2.8f, 1.8f, false, "SECURITY DOOR");
    doors.emplace_back(6, Vec2{12.0f, 45.5f}, 0.4f, 2.8f, 1.6f, true,  "REACTOR AIRLOCK");

    // Pickups & Combat Shotgun in Loading Bay
    entities.push_back({EntityType::Keycard, Vec2{-21.0f, 12.0f},  0.6f, 0.7f, 0.7f, 0, true});
    entities.push_back({EntityType::AmmoBox, Vec2{-5.0f,  6.5f},   0.0f, 0.8f, 0.7f, 2, true});
    entities.push_back({EntityType::Medkit,  Vec2{19.0f, -15.0f}, -0.2f, 0.8f, 0.7f, 1, true});
    entities.push_back({EntityType::AmmoBox, Vec2{5.0f,  -15.0f}, -0.2f, 0.8f, 0.7f, 2, true});
    entities.push_back({EntityType::Medkit,  Vec2{36.0f,  7.0f},  -0.3f, 0.8f, 0.7f, 1, true});
    entities.push_back({EntityType::AmmoBox, Vec2{43.0f,  6.0f},  -0.3f, 0.8f, 0.7f, 2, true});
    entities.push_back({EntityType::Shotgun, Vec2{49.0f,  15.0f}, -0.1f, 1.1f, 0.6f, 7, true});
    entities.push_back({EntityType::Medkit,  Vec2{33.0f,  63.0f}, -0.4f, 0.8f, 0.7f, 1, true});
    entities.push_back({EntityType::AmmoBox, Vec2{33.0f,  53.0f}, -0.4f, 0.8f, 0.7f, 2, true});
    entities.push_back({EntityType::Medkit,  Vec2{4.0f,   62.0f},  0.0f, 0.8f, 0.7f, 1, true});

    // 11 Hostiles (7 Stalkers + 4 Plasma Spitters)
    entities.push_back({EntityType::Enemy,   Vec2{8.0f,  -10.0f}, -0.2f, 1.1f, 1.6f, 3, true, 105});
    entities.push_back({EntityType::Spitter, Vec2{16.0f, -13.0f}, -0.2f, 1.2f, 1.8f, 5, true, 140});
    entities.push_back({EntityType::Enemy,   Vec2{-10.0f, 16.0f},  0.0f, 1.1f, 1.6f, 3, true, 105});
    entities.push_back({EntityType::Spitter, Vec2{-21.0f, 15.0f},  0.2f, 1.2f, 1.8f, 5, true, 140});
    entities.push_back({EntityType::Enemy,   Vec2{33.0f,  14.0f}, -0.3f, 1.1f, 1.6f, 3, true, 105});
    entities.push_back({EntityType::Enemy,   Vec2{47.0f,  9.0f},  -0.3f, 1.1f, 1.6f, 3, true, 105});
    entities.push_back({EntityType::Spitter, Vec2{48.0f,  16.0f}, -0.3f, 1.2f, 1.8f, 5, true, 140});
    entities.push_back({EntityType::Enemy,   Vec2{12.0f,  38.0f},  0.4f, 1.1f, 1.6f, 3, true, 105});
    entities.push_back({EntityType::Enemy,   Vec2{8.0f,   56.0f},  0.0f, 1.2f, 1.7f, 3, true, 120});
    entities.push_back({EntityType::Spitter, Vec2{16.0f,  60.0f},  0.0f, 1.3f, 1.9f, 5, true, 170});
    entities.push_back({EntityType::Spitter, Vec2{31.0f,  58.0f}, -0.4f, 1.2f, 1.8f, 5, true, 150});

    // Reactor Purge Console
    entities.push_back({EntityType::Console, Vec2{12.0f, 66.0f}, 0.0f, 1.6f, 2.2f, 4, true});

    player = Player(Vec2{12.0f, 12.0f}, 1.57f, 1.6f, 0);
    player.moveSpeed = 6.0f;

    promptText.clear();
    statusMessage = "CONTAINMENT BREACH — REACH REACTOR PURGE CONSOLE";
    statusMessageTimer = 3.5f;
    damageFlashTimer = 0.0f;
    hitMarkerTimer = 0.0f;
    elapsedTime = 0.0f;
    kills = 0;
}

void Application::init()
{
    InitWindow(WIN_WIDTH, WIN_HEIGHT, "ABYSS — Sector FPS Engine");
    SetTargetFPS(60);

    textures.init();
    sfx.init();
    setupWorld();
    state = GameState::Title;

    Image img;
    img.data = framebuffer.pixels.data();
    img.width = FB_WIDTH;
    img.height = FB_HEIGHT;
    img.mipmaps = 1;
    img.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;

    texture = LoadTextureFromImage(img);
    isInitialized = true;
}

std::vector<bool> Application::getBlockedSectors() const
{
    std::vector<bool> blocked(world.sectors.size(), false);
    for (const auto& d : doors)
    {
        if (d.sectorId >= 0 && d.sectorId < static_cast<int>(blocked.size()))
        {
            if (world.sectors[d.sectorId].ceilingHeight < 2.0f)
                blocked[d.sectorId] = true;
        }
    }
    return blocked;
}

void Application::resolveCollisions(Vec2& pos, int sectorId, float radius, const std::vector<bool>& blocked)
{
    if (sectorId < 0 || sectorId >= static_cast<int>(world.sectors.size()))
        return;

    const Sector& sec = world.sectors[sectorId];
    for (const auto& w : sec.walls)
    {
        bool isBlockedPortal = (w.portalSector >= 0 && w.portalSector < static_cast<int>(blocked.size()) && blocked[w.portalSector]);
        if (w.portalSector >= 0 && !isBlockedPortal)
            continue;

        float abx = w.p1.x - w.p0.x;
        float aby = w.p1.y - w.p0.y;
        float apx = pos.x - w.p0.x;
        float apy = pos.y - w.p0.y;

        float abLenSq = abx * abx + aby * aby;
        if (abLenSq < 0.0001f) continue;

        float t = std::clamp((apx * abx + apy * aby) / abLenSq, 0.0f, 1.0f);
        float closestX = w.p0.x + t * abx;
        float closestY = w.p0.y + t * aby;

        float dx = pos.x - closestX;
        float dy = pos.y - closestY;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist < radius && dist > 0.0001f)
        {
            float overlap = radius - dist;
            pos.x += (dx / dist) * overlap;
            pos.y += (dy / dist) * overlap;
        }
    }
}

void Application::fireRay(float rayAngle, int damage, const std::vector<bool>& blocked)
{
    Vec2 dir{std::cos(rayAngle), std::sin(rayAngle)};
    float wallDist = world.castRay(player.position, dir, 65.0f, blocked);

    int bestEnemy = -1;
    float bestDist = wallDist;

    for (size_t i = 0; i < entities.size(); ++i)
    {
        const Entity& e = entities[i];
        if (!e.active || (e.type != EntityType::Enemy && e.type != EntityType::Spitter))
            continue;

        float dx = e.position.x - player.position.x;
        float dy = e.position.y - player.position.y;
        float forwardDist = dx * dir.x + dy * dir.y;
        float perpDist = std::abs(-dx * dir.y + dy * dir.x);

        if (forwardDist > 0.2f && forwardDist < bestDist && perpDist <= e.width * 0.55f)
        {
            bestDist = forwardDist;
            bestEnemy = static_cast<int>(i);
        }
    }

    if (bestEnemy != -1)
    {
        Entity& target = entities[bestEnemy];
        target.hp -= damage;
        target.hitFlashTimer = 0.12f;
        hitMarkerTimer = 0.14f;
        sfx.play(sfx.enemyHit);
        if (target.hp <= 0)
        {
            target.active = false;
            kills++;
            statusMessage = (target.type == EntityType::Spitter) ? "ALPHA SPITTER ELIMINATED" : "ANOMALY NEUTRALIZED";
            statusMessageTimer = 1.6f;
        }
    }
    else if (wallDist < 64.0f)
    {
        float sparkDist = std::max(0.25f, wallDist - 0.15f);
        Entity spark;
        spark.type = EntityType::Spark;
        spark.position = player.position + dir * sparkDist;
        spark.z = player.eyeZ - 0.2f;
        spark.width = 0.45f;
        spark.height = 0.45f;
        spark.textureId = 8;
        spark.lifeTimer = 0.09f;
        entities.push_back(spark);
    }
}

void Application::handleShooting(const std::vector<bool>& blocked)
{
    if (player.weaponIndex == 0)
    {
        fireRay(player.angle, 35, blocked);
    }
    else
    {
        const float spread[] = {-0.08f, -0.04f, 0.0f, 0.04f, 0.08f};
        for (float off : spread)
            fireRay(player.angle + off, 28, blocked);
    }
}

void Application::updateEntities(float dt, const std::vector<bool>& blocked)
{
    std::vector<Entity> spawned;

    for (auto& e : entities)
    {
        if (!e.active) continue;

        if (e.hitFlashTimer > 0.0f) e.hitFlashTimer -= dt;
        if (e.attackCooldown > 0.0f) e.attackCooldown -= dt;

        if (e.type == EntityType::Spark)
        {
            e.lifeTimer -= dt;
            if (e.lifeTimer <= 0.0f) e.active = false;
            continue;
        }

        if (e.type == EntityType::Projectile)
        {
            Vec2 step = e.velocity * dt;
            float stepLen = step.length();
            if (stepLen > 0.0001f)
            {
                Vec2 dir = step * (1.0f / stepLen);
                if (world.castRay(e.position, dir, stepLen + 0.15f, blocked) <= stepLen + 0.15f)
                {
                    e.active = false;
                    continue;
                }
            }
            e.position += step;
            if ((player.position - e.position).length() < 0.65f)
            {
                e.active = false;
                player.hp = std::max(0, player.hp - 16);
                damageFlashTimer = 0.25f;
                sfx.play(sfx.hurt);
                if (player.hp <= 0) state = GameState::Dead;
            }
            continue;
        }

        float dist = (player.position - e.position).length();

        if (e.type == EntityType::Keycard && dist < 1.15f)
        {
            e.active = false;
            player.hasKeycard = true;
            statusMessage = "BLUE SECURITY KEYCARD ACQUIRED";
            statusMessageTimer = 3.0f;
            sfx.play(sfx.pickup);
        }
        else if (e.type == EntityType::Medkit && dist < 1.15f && player.hp < player.maxHp)
        {
            e.active = false;
            player.hp = std::min(player.maxHp, player.hp + 35);
            statusMessage = "MEDKIT +35 HP";
            statusMessageTimer = 2.0f;
            sfx.play(sfx.pickup);
        }
        else if (e.type == EntityType::AmmoBox && dist < 1.15f)
        {
            e.active = false;
            player.reserveAmmo += 12;
            player.shells += 4;
            statusMessage = "AMMO +12  |  SHELLS +4";
            statusMessageTimer = 2.0f;
            sfx.play(sfx.pickup);
        }
        else if (e.type == EntityType::Shotgun && dist < 1.25f)
        {
            e.active = false;
            player.hasShotgun = true;
            player.shells += 8;
            player.weaponIndex = 1;
            statusMessage = "COMBAT SHOTGUN ACQUIRED [PRESS 1/2 TO SWITCH]";
            statusMessageTimer = 3.5f;
            sfx.play(sfx.pickup);
        }
        else if (e.type == EntityType::Console && dist < 3.5f)
        {
            promptText = "[E] ACTIVATE REACTOR PURGE CONSOLE";
            if (IsKeyPressed(KEY_E))
            {
                sfx.play(sfx.pickup);
                state = GameState::Won;
            }
        }
        else if (e.type == EntityType::Enemy || e.type == EntityType::Spitter)
        {
            bool hasLOS = false;
            Vec2 toPlayer{0.0f, 0.0f};
            if (dist < 26.0f && dist > 0.01f)
            {
                toPlayer = (player.position - e.position) * (1.0f / dist);
                hasLOS = (world.castRay(e.position, toPlayer, dist, blocked) >= dist - 0.35f);
            }

            if (hasLOS)
            {
                float moveSpd = (e.type == EntityType::Enemy) ? 3.8f : 2.3f;
                float stopDist = (e.type == EntityType::Enemy) ? 1.0f : 5.5f;
                if (dist > stopDist)
                {
                    e.position += toPlayer * (moveSpd * dt);
                    int eSec = world.findSector(e.position);
                    if (eSec != -1)
                    {
                        e.z = world.sectors[eSec].floorHeight;
                        resolveCollisions(e.position, eSec, 0.5f, blocked);
                    }
                }

                if (e.type == EntityType::Spitter && dist > 2.0f && e.attackCooldown <= 0.0f)
                {
                    Entity bolt;
                    bolt.type = EntityType::Projectile;
                    bolt.position = e.position + toPlayer * 0.6f;
                    bolt.z = e.z + 0.85f;
                    bolt.width = 0.4f;
                    bolt.height = 0.4f;
                    bolt.textureId = 6;
                    bolt.velocity = toPlayer * 11.5f;
                    spawned.push_back(bolt);
                    e.attackCooldown = 1.65f;
                }
            }

            if (dist < 1.3f && e.attackCooldown <= 0.0f)
            {
                player.hp = std::max(0, player.hp - 18);
                e.attackCooldown = 0.65f;
                damageFlashTimer = 0.25f;
                sfx.play(sfx.hurt);
                if (player.hp <= 0) state = GameState::Dead;
            }
        }
    }

    if (!spawned.empty())
        entities.insert(entities.end(), spawned.begin(), spawned.end());

    entities.erase(
        std::remove_if(entities.begin(), entities.end(),
                       [](const Entity& e) {
                           return (e.type == EntityType::Projectile || e.type == EntityType::Spark) && !e.active;
                       }),
        entities.end());
}

void Application::update(float dt)
{
    if (state == GameState::Title)
    {
        elapsedTime += dt;
        world.sectors[1].lightLevel = 0.72f + 0.12f * std::sin(elapsedTime * 11.0f);
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            DisableCursor();
            state = GameState::Playing;
            sfx.play(sfx.pickup);
        }
        return;
    }

    if (IsKeyPressed(KEY_TAB))
    {
        if (IsCursorHidden()) EnableCursor();
        else DisableCursor();
    }

    if (state != GameState::Playing)
    {
        if (IsKeyPressed(KEY_R))
        {
            setupWorld();
            DisableCursor();
            state = GameState::Playing;
        }
        return;
    }

    elapsedTime += dt;
    if (statusMessageTimer > 0.0f) statusMessageTimer -= dt;
    if (damageFlashTimer > 0.0f) damageFlashTimer -= dt;
    if (hitMarkerTimer > 0.0f) hitMarkerTimer -= dt;

    float flicker = std::sin(elapsedTime * 13.0f) * std::sin(elapsedTime * 29.0f);
    world.sectors[1].lightLevel = (flicker > 0.78f) ? 0.42f : 0.78f;
    world.sectors[7].lightLevel = (std::sin(elapsedTime * 7.0f) > 0.85f) ? 0.45f : 0.66f;
    world.sectors[2].lightLevel = 0.72f + 0.08f * std::sin(elapsedTime * 2.5f);

    std::vector<bool> blocked = getBlockedSectors();

    if (IsCursorHidden())
    {
        player.update(dt);

        if (IsKeyPressed(KEY_ONE)) player.weaponIndex = 0;
        if (IsKeyPressed(KEY_TWO) && player.hasShotgun) player.weaponIndex = 1;

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && player.shootTimer <= 0.0f)
        {
            if (player.weaponIndex == 0 && player.ammo > 0)
            {
                player.ammo--;
                player.shootTimer = 0.18f;
                sfx.play(sfx.shoot);
                handleShooting(blocked);
            }
            else if (player.weaponIndex == 1 && player.shells > 0)
            {
                player.shells--;
                player.shootTimer = 0.42f;
                sfx.play(sfx.shotgun);
                handleShooting(blocked);
            }
        }

        if (IsKeyPressed(KEY_R) && player.weaponIndex == 0 && player.ammo < 12 && player.reserveAmmo > 0)
        {
            int loaded = std::min(12 - player.ammo, player.reserveAmmo);
            player.ammo += loaded;
            player.reserveAmmo -= loaded;
            sfx.play(sfx.pickup);
        }
    }

    promptText.clear();
    for (auto& d : doors)
    {
        d.update(dt);
        world.sectors[d.sectorId].ceilingHeight = d.currentCeil;

        float doorDist = (player.position - d.center).length();
        if (!d.isOpen && !d.isOpening && doorDist < 5.0f)
        {
            if (d.requiresKeycard && !player.hasKeycard)
            {
                promptText = d.label + " LOCKED — NEEDS BLUE KEYCARD";
                if (IsKeyPressed(KEY_E)) sfx.play(sfx.locked);
            }
            else
            {
                promptText = "[E] OPEN " + d.label;
                if (IsKeyPressed(KEY_E))
                {
                    d.open();
                    sfx.play(sfx.door);
                    statusMessage = d.label + " OPENING";
                    statusMessageTimer = 2.0f;
                }
            }
        }
    }

    blocked = getBlockedSectors();
    resolveCollisions(player.position, player.currentSector, 0.45f, blocked);

    int foundSec = world.findSector(player.position);
    if (foundSec != -1)
    {
        player.currentSector = foundSec;
        player.eyeZ = world.sectors[foundSec].floorHeight + 1.6f;
    }

    updateEntities(dt, blocked);
}

void Application::drawWeaponHUD()
{
    float bobX = std::cos(player.walkTimer) * 10.0f;
    float bobY = std::abs(std::sin(player.walkTimer)) * 8.0f;
    float maxShoot = (player.weaponIndex == 0) ? 0.18f : 0.42f;
    float recoilY = (player.shootTimer > 0.0f) ? (player.shootTimer / maxShoot) * -28.0f : 0.0f;

    int gx = static_cast<int>(WIN_WIDTH * 0.62f + bobX);
    int gy = static_cast<int>(WIN_HEIGHT - 160 + bobY + recoilY);

    if (player.weaponIndex == 0)
    {
        DrawRectangle(gx - 25, gy + 60, 90, 110, Color{45, 50, 60, 255});
        DrawRectangle(gx + 5,  gy + 40, 42, 80,  Color{25, 25, 28, 255});
        DrawRectangle(gx + 10, gy + 50, 32, 60,  Color{35, 35, 40, 255});
        DrawRectangle(gx - 15, gy - 30, 65, 80,  Color{70, 75, 85, 255});
        DrawRectangle(gx - 10, gy - 25, 55, 35,  Color{90, 95, 105, 255});
        DrawRectangle(gx + 14, gy - 38, 7,  9,   Color{30, 30, 30, 255});
        DrawRectangle(gx + 16, gy - 36, 3,  4,   Color{0, 255, 100, 255});
    }
    else
    {
        DrawRectangle(gx - 35, gy + 65, 115, 115, Color{45, 50, 60, 255});
        DrawRectangle(gx - 12, gy + 15, 72, 85,  Color{95, 55, 30, 255});
        DrawRectangle(gx - 18, gy - 48, 84, 72,  Color{55, 60, 68, 255});
        DrawRectangle(gx - 8,  gy - 42, 26, 58,  Color{85, 92, 102, 255});
        DrawRectangle(gx + 30, gy - 42, 26, 58,  Color{85, 92, 102, 255});
        DrawRectangle(gx + 21, gy - 54, 6,  8,   Color{255, 180, 40, 255});
    }

    if (player.shootTimer > maxShoot - 0.08f)
    {
        int mx = gx + ((player.weaponIndex == 0) ? 17 : 24);
        int my = gy - ((player.weaponIndex == 0) ? 45 : 62);
        int rad = (player.weaponIndex == 0) ? 28 : 44;
        DrawCircle(mx, my, static_cast<float>(rad), Color{255, 200, 30, 220});
        DrawCircle(mx, my, rad * 0.55f, Color{255, 255, 210, 255});
    }
}

void Application::drawGameHUD()
{
    const char* secNames[] = {
        "Sector 0: Central Laboratory",
        "Sector 1: Maintenance Hallway",
        "Sector 2: Generator Core",
        "Sector 3: Security & Control Room",
        "Sector 4: Storage Warehouse",
        "Sector 5: Security Doorway",
        "Sector 6: Reactor Airlock",
        "Sector 7: Bio-Containment Wing",
        "Sector 8: Loading Bay / Armory",
        "Sector 9: Coolant Chamber",
        "Sector 10: Server Vault"
    };
    int sId = std::clamp(player.currentSector, 0, 10);
    DrawText(secNames[sId], 14, 14, 20, RAYWHITE);

    const char* objective = "OBJECTIVE: Find Security Keycard (West -> Server Vault)";
    if (player.hasKeycard && !doors[1].isOpen)
        objective = "OBJECTIVE: Unlock Reactor Airlock (North Hallway)";
    else if (doors[1].isOpen)
        objective = "OBJECTIVE: Activate Purge Console in Generator Core";
    DrawText(objective, 14, 38, 16, SKYBLUE);

    int aliveEnemies = 0;
    for (const auto& e : entities)
    {
        if (e.active && (e.type == EntityType::Enemy || e.type == EntityType::Spitter))
            aliveEnemies++;
    }
    DrawText(("HOSTILES REMAINING: " + std::to_string(aliveEnemies)).c_str(), 14, 58, 15, LIGHTGRAY);

    if (statusMessageTimer > 0.0f && !statusMessage.empty())
    {
        int sw = MeasureText(statusMessage.c_str(), 20);
        DrawRectangle(WIN_WIDTH / 2 - sw / 2 - 14, 82, sw + 28, 30, Color{10, 15, 22, 200});
        DrawText(statusMessage.c_str(), WIN_WIDTH / 2 - sw / 2, 87, 20, GOLD);
    }

    if (!promptText.empty())
    {
        int pw = MeasureText(promptText.c_str(), 20);
        DrawRectangle(WIN_WIDTH / 2 - pw / 2 - 12, WIN_HEIGHT / 2 + 50, pw + 24, 34, Color{15, 20, 25, 210});
        DrawRectangleLines(WIN_WIDTH / 2 - pw / 2 - 12, WIN_HEIGHT / 2 + 50, pw + 24, 34, ORANGE);
        DrawText(promptText.c_str(), WIN_WIDTH / 2 - pw / 2, WIN_HEIGHT / 2 + 57, 20, YELLOW);
    }

    Color hpCol = (player.hp > 50) ? GREEN : ((player.hp > 25) ? ORANGE : RED);
    DrawText(("HP: " + std::to_string(player.hp)).c_str(), 20, WIN_HEIGHT - 78, 24, hpCol);

    if (player.weaponIndex == 0)
    {
        DrawText(("PISTOL: " + std::to_string(player.ammo) + " / " + std::to_string(player.reserveAmmo)).c_str(),
                 20, WIN_HEIGHT - 46, 22, YELLOW);
    }
    else
    {
        DrawText(("SHOTGUN SHELLS: " + std::to_string(player.shells)).c_str(),
                 20, WIN_HEIGHT - 46, 22, ORANGE);
    }

    if (player.hasShotgun)
        DrawText("[1] PISTOL  [2] SHOTGUN", 20, WIN_HEIGHT - 102, 14, LIGHTGRAY);

    if (player.hasKeycard)
    {
        DrawRectangle(195, WIN_HEIGHT - 77, 130, 24, Color{20, 80, 160, 220});
        DrawRectangleLines(195, WIN_HEIGHT - 77, 130, 24, SKYBLUE);
        DrawText("BLUE KEYCARD", 203, WIN_HEIGHT - 73, 15, RAYWHITE);
    }
}

void Application::drawMinimap()
{
    int rx = WIN_WIDTH - 175;
    int ry = 15;
    int rw = 160;
    int rh = 185;
    DrawRectangle(rx, ry, rw, rh, Color{10, 15, 20, 220});
    DrawRectangleLines(rx, ry, rw, rh, DARKGRAY);

    float s = 1.75f;
    float offX = rx + 52.0f;
    float offY = ry + 14.0f;

    for (size_t i = 0; i < world.sectors.size(); ++i)
    {
        for (const auto& w : world.sectors[i].walls)
        {
            Color col = (w.portalSector >= 0) ? Color{50, 200, 255, 200} : Color{160, 160, 160, 255};
            for (const auto& d : doors)
            {
                if (static_cast<int>(i) == d.sectorId)
                    col = d.isOpen ? GREEN : ORANGE;
            }
            DrawLine(static_cast<int>(offX + w.p0.x * s), static_cast<int>(offY + (72.0f - w.p0.y) * s),
                     static_cast<int>(offX + w.p1.x * s), static_cast<int>(offY + (72.0f - w.p1.y) * s), col);
        }
    }

    for (const auto& e : entities)
    {
        if (!e.active || e.type == EntityType::Projectile || e.type == EntityType::Spark) continue;
        Color ecol = (e.type == EntityType::Enemy || e.type == EntityType::Spitter) ? RED
                   : ((e.type == EntityType::Keycard || e.type == EntityType::Console) ? SKYBLUE
                   : ((e.type == EntityType::Shotgun) ? GOLD : GREEN));
        DrawCircle(static_cast<int>(offX + e.position.x * s),
                   static_cast<int>(offY + (72.0f - e.position.y) * s), 2, ecol);
    }

    int px = static_cast<int>(offX + player.position.x * s);
    int py = static_cast<int>(offY + (72.0f - player.position.y) * s);
    DrawCircle(px, py, 3, YELLOW);
    DrawLine(px, py,
             px + static_cast<int>(std::cos(player.angle) * 7.0f),
             py - static_cast<int>(std::sin(player.angle) * 7.0f), YELLOW);
}

void Application::drawTitleOverlay()
{
    DrawRectangle(0, 0, WIN_WIDTH, WIN_HEIGHT, Color{6, 10, 14, 195});
    DrawRectangleLines(60, 45, WIN_WIDTH - 120, WIN_HEIGHT - 90, Color{60, 180, 220, 160});

    const char* title = "ABYSS";
    int tw = MeasureText(title, 64);
    DrawText(title, WIN_WIDTH / 2 - tw / 2, 85, 64, SKYBLUE);

    const char* sub = "SUB-LEVEL 4  //  CONTAINMENT BREACH";
    int sw = MeasureText(sub, 20);
    DrawText(sub, WIN_WIDTH / 2 - sw / 2, 162, 20, GOLD);

    DrawText("MISSION BRIEF:", 160, 220, 18, RAYWHITE);
    DrawText("- Retrieve the Blue Security Keycard from the West Server Vault.", 160, 248, 16, LIGHTGRAY);
    DrawText("- Scavenge supplies & weapons in Bio-Containment and the East Armory.", 160, 272, 16, LIGHTGRAY);
    DrawText("- Unlock the Reactor Airlock and trigger the Purge Console.", 160, 296, 16, LIGHTGRAY);

    DrawText("CONTROLS:  WASD Move  |  SHIFT Sprint  |  MOUSE Aim  |  LMB Shoot  |  R Reload  |  E Use  |  1/2 Weapons",
             96, 355, 14, Color{150, 210, 170, 255});

    if (static_cast<int>(elapsedTime * 2.0f) % 2 == 0)
    {
        const char* startTxt = "[ PRESS ENTER OR CLICK TO DEPLOY ]";
        int stw = MeasureText(startTxt, 24);
        DrawText(startTxt, WIN_WIDTH / 2 - stw / 2, 415, 24, YELLOW);
    }
}

void Application::drawEndOverlay()
{
    DrawRectangle(0, 0, WIN_WIDTH, WIN_HEIGHT, Color{0, 0, 0, 195});
    const char* title = (state == GameState::Won) ? "INCIDENT CONTAINED — YOU ESCAPED!" : "CRITICAL INJURY — SIGNAL LOST";
    Color titleCol = (state == GameState::Won) ? GREEN : RED;
    int tw = MeasureText(title, 34);
    DrawText(title, WIN_WIDTH / 2 - tw / 2, WIN_HEIGHT / 2 - 60, 34, titleCol);

    int mins = static_cast<int>(elapsedTime) / 60;
    int secs = static_cast<int>(elapsedTime) % 60;
    char stats[96];
    std::snprintf(stats, sizeof(stats), "TIME: %02d:%02d   |   HOSTILES CLEARED: %d / 11   |   HP: %d",
                  mins, secs, kills, player.hp);
    int stw = MeasureText(stats, 20);
    DrawText(stats, WIN_WIDTH / 2 - stw / 2, WIN_HEIGHT / 2 - 8, 20, GOLD);

    const char* sub = "Press [R] to Restart  |  [ESC] to Quit";
    int sw = MeasureText(sub, 20);
    DrawText(sub, WIN_WIDTH / 2 - sw / 2, WIN_HEIGHT / 2 + 38, 20, LIGHTGRAY);
}

void Application::render()
{
    renderer.render(framebuffer, world, textures, entities, player);
    UpdateTexture(texture, framebuffer.pixels.data());

    Rectangle src = {0.0f, 0.0f, (float)FB_WIDTH, (float)FB_HEIGHT};
    Rectangle dst = {0.0f, 0.0f, (float)WIN_WIDTH, (float)WIN_HEIGHT};

    BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(texture, src, dst, {0.0f, 0.0f}, 0.0f, WHITE);

        if (state == GameState::Title)
        {
            drawTitleOverlay();
            EndDrawing();
            return;
        }

        if (damageFlashTimer > 0.0f)
        {
            unsigned char alpha = static_cast<unsigned char>((damageFlashTimer / 0.25f) * 110.0f);
            DrawRectangle(0, 0, WIN_WIDTH, WIN_HEIGHT, Color{200, 20, 20, alpha});
        }
        else if (player.hp > 0 && player.hp <= 30)
        {
            unsigned char pulse = static_cast<unsigned char>(28.0f + 22.0f * std::sin(elapsedTime * 6.0f));
            DrawRectangle(0, 0, WIN_WIDTH, WIN_HEIGHT, Color{180, 10, 10, pulse});
        }

        int cx = WIN_WIDTH / 2;
        int cy = WIN_HEIGHT / 2;
        int spread = (player.shootTimer > 0.0f) ? 6 : 0;
        DrawLine(cx - 6 - spread, cy, cx - 2, cy, GREEN);
        DrawLine(cx + 2, cy, cx + 6 + spread, cy, GREEN);
        DrawLine(cx, cy - 6 - spread, cx, cy - 2, GREEN);
        DrawLine(cx, cy + 2, cx, cy + 6 + spread, GREEN);

        if (hitMarkerTimer > 0.0f)
        {
            DrawLine(cx - 10, cy - 10, cx - 4, cy - 4, RED);
            DrawLine(cx + 10, cy - 10, cx + 4, cy - 4, RED);
            DrawLine(cx - 10, cy + 10, cx - 4, cy + 4, RED);
            DrawLine(cx + 10, cy + 10, cx + 4, cy + 4, RED);
        }

        drawMinimap();
        drawWeaponHUD();
        drawGameHUD();
        DrawFPS(WIN_WIDTH - 80, WIN_HEIGHT - 30);

        if (state != GameState::Playing)
            drawEndOverlay();
    EndDrawing();
}

void Application::run()
{
    init();
    while (!WindowShouldClose())
    {
        update(GetFrameTime());
        render();
    }
    shutdown();
}

void Application::shutdown()
{
    if (isInitialized)
    {
        sfx.shutdown();
        UnloadTexture(texture);
        CloseWindow();
        isInitialized = false;
    }
}
