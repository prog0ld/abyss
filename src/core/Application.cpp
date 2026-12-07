#include "core/Application.hpp"
#include <cmath>
#include <algorithm>
#include <cstdio>

void Application::setupWorld()
{
    world.sectors.clear();
    doors.clear();
    entities.clear();

    // 0: Entry Decontamination Hall (X: 0..14, Y: 0..12)
    Sector entry(0.0f, 3.2f, Framebuffer::rgba(60, 65, 72), Framebuffer::rgba(30, 34, 40),
                 0.82f, 0.88f, 0.96f, 4, 2);
    entry.addWall(Vec2{0.0f, 0.0f},  Vec2{14.0f, 0.0f}, -1, 0);
    entry.addWall(Vec2{14.0f, 0.0f}, Vec2{14.0f, 4.0f}, -1, 0);
    entry.addWall(Vec2{14.0f, 4.0f}, Vec2{14.0f, 8.0f},  7, 1); // East -> Bio-Vats
    entry.addWall(Vec2{14.0f, 8.0f}, Vec2{14.0f, 12.0f},-1, 0);
    entry.addWall(Vec2{14.0f, 12.0f},Vec2{9.0f, 12.0f}, -1, 0);
    entry.addWall(Vec2{9.0f, 12.0f}, Vec2{5.0f, 12.0f},  1, 1); // North -> Junction
    entry.addWall(Vec2{5.0f, 12.0f}, Vec2{0.0f, 12.0f}, -1, 0);
    entry.addWall(Vec2{0.0f, 12.0f}, Vec2{0.0f, 8.0f},  -1, 0);
    entry.addWall(Vec2{0.0f, 8.0f},  Vec2{0.0f, 4.0f},   5, 1); // West -> Security Door
    entry.addWall(Vec2{0.0f, 4.0f},  Vec2{0.0f, 0.0f},  -1, 0);
    world.addSector(entry);

    // 1: Central Junction Corridor (X: 5..9, Y: 12..28) - emergency red glow
    Sector junction(0.2f, 2.8f, Framebuffer::rgba(58, 48, 48), Framebuffer::rgba(32, 20, 20),
                    0.95f, 0.48f, 0.48f, 5, 2);
    junction.addWall(Vec2{5.0f, 12.0f}, Vec2{9.0f, 12.0f},  0, 1);
    junction.addWall(Vec2{9.0f, 12.0f}, Vec2{9.0f, 18.0f}, -1, 2);
    junction.addWall(Vec2{9.0f, 18.0f}, Vec2{9.0f, 22.0f},  9, 1); // East -> Raised Catwalk
    junction.addWall(Vec2{9.0f, 22.0f}, Vec2{9.0f, 28.0f}, -1, 2);
    junction.addWall(Vec2{9.0f, 28.0f}, Vec2{5.0f, 28.0f},  6, 1); // North -> Reactor Airlock
    junction.addWall(Vec2{5.0f, 28.0f}, Vec2{5.0f, 22.0f}, -1, 2);
    junction.addWall(Vec2{5.0f, 22.0f}, Vec2{5.0f, 18.0f},  8, 1); // West -> Med-Bay
    junction.addWall(Vec2{5.0f, 18.0f}, Vec2{5.0f, 12.0f}, -1, 2);
    world.addSector(junction);

    // 2: Reactor Core Atrium (X: -6..20, Y: 29..47) - cyan glow
    Sector reactor(0.0f, 5.5f, Framebuffer::rgba(45, 55, 68), Framebuffer::rgba(20, 28, 38),
                   0.58f, 0.85f, 1.05f, 5, 3);
    reactor.addWall(Vec2{5.0f, 29.0f},  Vec2{9.0f, 29.0f},   6, 1);
    reactor.addWall(Vec2{9.0f, 29.0f},  Vec2{20.0f, 29.0f}, -1, 0);
    reactor.addWall(Vec2{20.0f, 29.0f}, Vec2{20.0f, 35.0f}, -1, 2);
    reactor.addWall(Vec2{20.0f, 35.0f}, Vec2{20.0f, 41.0f}, 13, 1); // East -> Turbine Room
    reactor.addWall(Vec2{20.0f, 41.0f}, Vec2{20.0f, 47.0f}, -1, 2);
    reactor.addWall(Vec2{20.0f, 47.0f}, Vec2{10.0f, 47.0f}, -1, 3);
    reactor.addWall(Vec2{10.0f, 47.0f}, Vec2{4.0f, 47.0f},   4, 1); // North -> Purge Sanctum
    reactor.addWall(Vec2{4.0f, 47.0f},  Vec2{-6.0f, 47.0f}, -1, 3);
    reactor.addWall(Vec2{-6.0f, 47.0f}, Vec2{-6.0f, 41.0f}, -1, 2);
    reactor.addWall(Vec2{-6.0f, 41.0f}, Vec2{-6.0f, 35.0f}, 12, 1); // West -> Coolant Bay
    reactor.addWall(Vec2{-6.0f, 35.0f}, Vec2{-6.0f, 29.0f}, -1, 2);
    reactor.addWall(Vec2{-6.0f, 29.0f}, Vec2{5.0f, 29.0f},  -1, 0);
    world.addSector(reactor);

    // 3: Security Checkpoint (X: -12..-1, Y: 1..12)
    Sector security(0.0f, 2.9f, Framebuffer::rgba(52, 60, 56), Framebuffer::rgba(26, 30, 28),
                    0.78f, 0.90f, 0.82f, 4, 2);
    security.addWall(Vec2{-12.0f, 1.0f},  Vec2{-1.0f, 1.0f},  -1, 0);
    security.addWall(Vec2{-1.0f, 1.0f},   Vec2{-1.0f, 4.0f},  -1, 0);
    security.addWall(Vec2{-1.0f, 4.0f},   Vec2{-1.0f, 8.0f},   5, 1);
    security.addWall(Vec2{-1.0f, 8.0f},   Vec2{-1.0f, 12.0f}, -1, 0);
    security.addWall(Vec2{-1.0f, 12.0f},  Vec2{-4.0f, 12.0f}, -1, 0);
    security.addWall(Vec2{-4.0f, 12.0f},  Vec2{-8.0f, 12.0f},  8, 1); // North -> Med-Bay loop
    security.addWall(Vec2{-8.0f, 12.0f},  Vec2{-12.0f, 12.0f},-1, 0);
    security.addWall(Vec2{-12.0f, 12.0f}, Vec2{-12.0f, 8.0f}, -1, 3);
    security.addWall(Vec2{-12.0f, 8.0f},  Vec2{-12.0f, 4.0f}, 10, 1); // West -> Server Vault
    security.addWall(Vec2{-12.0f, 4.0f},  Vec2{-12.0f, 1.0f}, -1, 3);
    world.addSector(security);

    // 4: Purge Control Sanctum (X: 1..13, Y: 47..56) - raised +0.5m platform
    Sector sanctum(0.5f, 3.8f, Framebuffer::rgba(48, 62, 68), Framebuffer::rgba(22, 32, 36),
                   0.68f, 0.96f, 1.04f, 5, 3);
    sanctum.addWall(Vec2{4.0f, 47.0f},  Vec2{10.0f, 47.0f},  2, 1);
    sanctum.addWall(Vec2{10.0f, 47.0f}, Vec2{13.0f, 47.0f}, -1, 3);
    sanctum.addWall(Vec2{13.0f, 47.0f}, Vec2{13.0f, 56.0f}, -1, 3);
    sanctum.addWall(Vec2{13.0f, 56.0f}, Vec2{1.0f, 56.0f},  -1, 3);
    sanctum.addWall(Vec2{1.0f, 56.0f},  Vec2{1.0f, 47.0f},  -1, 3);
    sanctum.addWall(Vec2{1.0f, 47.0f},  Vec2{4.0f, 47.0f},  -1, 3);
    world.addSector(sanctum);

    // 5: Security Doorway (X: -1..0, Y: 4..8)
    Sector secDoor(0.0f, 0.0f, Framebuffer::rgba(45, 45, 50), Framebuffer::rgba(25, 25, 30),
                   0.85f, 0.85f, 0.90f, 4, 2);
    secDoor.addWall(Vec2{0.0f, 4.0f},  Vec2{0.0f, 8.0f},   0, 1);
    secDoor.addWall(Vec2{0.0f, 8.0f},  Vec2{-1.0f, 8.0f}, -1, 0);
    secDoor.addWall(Vec2{-1.0f, 8.0f}, Vec2{-1.0f, 4.0f},  3, 1);
    secDoor.addWall(Vec2{-1.0f, 4.0f}, Vec2{0.0f, 4.0f},  -1, 0);
    world.addSector(secDoor);

    // 6: Reactor Airlock (X: 5..9, Y: 28..29) - locked door
    Sector reactDoor(0.2f, 0.2f, Framebuffer::rgba(50, 35, 35), Framebuffer::rgba(30, 20, 20),
                     0.85f, 0.65f, 0.65f, 5, 2);
    reactDoor.addWall(Vec2{5.0f, 28.0f}, Vec2{9.0f, 28.0f},  1, 1);
    reactDoor.addWall(Vec2{9.0f, 28.0f}, Vec2{9.0f, 29.0f}, -1, 0);
    reactDoor.addWall(Vec2{9.0f, 29.0f}, Vec2{5.0f, 29.0f},  2, 1);
    reactDoor.addWall(Vec2{5.0f, 29.0f}, Vec2{5.0f, 28.0f}, -1, 0);
    world.addSector(reactDoor);

    // 7: Lower Bio-Vats (X: 14..28, Y: -2..12) - toxic green glow
    Sector bio( -0.4f, 3.5f, Framebuffer::rgba(42, 58, 44), Framebuffer::rgba(18, 28, 20),
                0.55f, 0.95f, 0.60f, 4, 2);
    bio.addWall(Vec2{14.0f, -2.0f}, Vec2{28.0f, -2.0f}, -1, 2);
    bio.addWall(Vec2{28.0f, -2.0f}, Vec2{28.0f, 12.0f}, -1, 3);
    bio.addWall(Vec2{28.0f, 12.0f}, Vec2{22.0f, 12.0f}, -1, 2);
    bio.addWall(Vec2{22.0f, 12.0f}, Vec2{18.0f, 12.0f}, 11, 1); // North -> East Armory
    bio.addWall(Vec2{18.0f, 12.0f}, Vec2{14.0f, 12.0f}, -1, 2);
    bio.addWall(Vec2{14.0f, 12.0f}, Vec2{14.0f, 8.0f},  -1, 0);
    bio.addWall(Vec2{14.0f, 8.0f},  Vec2{14.0f, 4.0f},   0, 1);
    bio.addWall(Vec2{14.0f, 4.0f},  Vec2{14.0f, -2.0f}, -1, 0);
    world.addSector(bio);

    // 8: Med-Bay & West Loop (X: -9..5, Y: 12..23)
    Sector medbay(0.2f, 3.0f, Framebuffer::rgba(54, 66, 62), Framebuffer::rgba(24, 32, 30),
                  0.74f, 0.94f, 0.86f, 4, 0);
    medbay.addWall(Vec2{-9.0f, 12.0f}, Vec2{-8.0f, 12.0f}, -1, 0);
    medbay.addWall(Vec2{-8.0f, 12.0f}, Vec2{-4.0f, 12.0f},  3, 1); // South -> Security Checkpoint
    medbay.addWall(Vec2{-4.0f, 12.0f}, Vec2{5.0f, 12.0f},  -1, 0);
    medbay.addWall(Vec2{5.0f, 12.0f},  Vec2{5.0f, 18.0f},  -1, 2);
    medbay.addWall(Vec2{5.0f, 18.0f},  Vec2{5.0f, 22.0f},   1, 1); // East -> Junction
    medbay.addWall(Vec2{5.0f, 22.0f},  Vec2{5.0f, 23.0f},  -1, 2);
    medbay.addWall(Vec2{5.0f, 23.0f},  Vec2{-9.0f, 23.0f}, -1, 3);
    medbay.addWall(Vec2{-9.0f, 23.0f}, Vec2{-9.0f, 12.0f}, -1, 0);
    world.addSector(medbay);

    // 9: Raised Catwalk (X: 9..15, Y: 14..24) - +0.6m ledge
    Sector catwalk(0.6f, 3.2f, Framebuffer::rgba(62, 54, 44), Framebuffer::rgba(30, 26, 22),
                   0.92f, 0.78f, 0.58f, 5, 2);
    catwalk.addWall(Vec2{9.0f, 14.0f},  Vec2{15.0f, 14.0f}, -1, 2);
    catwalk.addWall(Vec2{15.0f, 14.0f}, Vec2{15.0f, 16.0f}, -1, 2);
    catwalk.addWall(Vec2{15.0f, 16.0f}, Vec2{15.0f, 20.0f}, 11, 1); // East -> Armory
    catwalk.addWall(Vec2{15.0f, 20.0f}, Vec2{15.0f, 24.0f}, -1, 2);
    catwalk.addWall(Vec2{15.0f, 24.0f}, Vec2{9.0f, 24.0f},  -1, 2);
    catwalk.addWall(Vec2{9.0f, 24.0f},  Vec2{9.0f, 22.0f},  -1, 2);
    catwalk.addWall(Vec2{9.0f, 22.0f},  Vec2{9.0f, 18.0f},   1, 1); // West -> Junction
    catwalk.addWall(Vec2{9.0f, 18.0f},  Vec2{9.0f, 14.0f},  -1, 2);
    world.addSector(catwalk);

    // 10: Server Vault (X: -21..-12, Y: 2..11) - blue glow
    Sector vault(0.3f, 2.9f, Framebuffer::rgba(40, 48, 66), Framebuffer::rgba(18, 22, 32),
                 0.58f, 0.78f, 1.05f, 5, 3);
    vault.addWall(Vec2{-21.0f, 2.0f},  Vec2{-12.0f, 2.0f},  -1, 3);
    vault.addWall(Vec2{-12.0f, 2.0f},  Vec2{-12.0f, 4.0f},  -1, 3);
    vault.addWall(Vec2{-12.0f, 4.0f},  Vec2{-12.0f, 8.0f},   3, 1);
    vault.addWall(Vec2{-12.0f, 8.0f},  Vec2{-12.0f, 11.0f}, -1, 3);
    vault.addWall(Vec2{-12.0f, 11.0f}, Vec2{-21.0f, 11.0f}, -1, 3);
    vault.addWall(Vec2{-21.0f, 11.0f}, Vec2{-21.0f, 2.0f},  -1, 3);
    world.addSector(vault);

    // 11: East Armory & Loading Bay (X: 15..27, Y: 12..24) - amber lighting
    Sector armory(-0.1f, 3.6f, Framebuffer::rgba(64, 54, 42), Framebuffer::rgba(30, 26, 20),
                  0.96f, 0.80f, 0.56f, 4, 2);
    armory.addWall(Vec2{15.0f, 12.0f}, Vec2{18.0f, 12.0f}, -1, 2);
    armory.addWall(Vec2{18.0f, 12.0f}, Vec2{22.0f, 12.0f},  7, 1); // South -> Bio-Vats
    armory.addWall(Vec2{22.0f, 12.0f}, Vec2{27.0f, 12.0f}, -1, 2);
    armory.addWall(Vec2{27.0f, 12.0f}, Vec2{27.0f, 24.0f}, -1, 3);
    armory.addWall(Vec2{27.0f, 24.0f}, Vec2{15.0f, 24.0f}, -1, 0);
    armory.addWall(Vec2{15.0f, 24.0f}, Vec2{15.0f, 20.0f}, -1, 2);
    armory.addWall(Vec2{15.0f, 20.0f}, Vec2{15.0f, 16.0f},  9, 1); // West -> Catwalk
    armory.addWall(Vec2{15.0f, 16.0f}, Vec2{15.0f, 12.0f}, -1, 2);
    world.addSector(armory);

    // 12: West Coolant Bay (X: -15..-6, Y: 32..44)
    Sector coolantW(-0.4f, 4.0f, Framebuffer::rgba(36, 56, 64), Framebuffer::rgba(16, 26, 30),
                    0.50f, 0.88f, 0.96f, 5, 2);
    coolantW.addWall(Vec2{-15.0f, 32.0f}, Vec2{-6.0f, 32.0f}, -1, 2);
    coolantW.addWall(Vec2{-6.0f, 32.0f},  Vec2{-6.0f, 35.0f}, -1, 0);
    coolantW.addWall(Vec2{-6.0f, 35.0f},  Vec2{-6.0f, 41.0f},  2, 1);
    coolantW.addWall(Vec2{-6.0f, 41.0f},  Vec2{-6.0f, 44.0f}, -1, 0);
    coolantW.addWall(Vec2{-6.0f, 44.0f},  Vec2{-15.0f, 44.0f},-1, 3);
    coolantW.addWall(Vec2{-15.0f, 44.0f}, Vec2{-15.0f, 32.0f},-1, 2);
    world.addSector(coolantW);

    // 13: East Turbine Room (X: 20..29, Y: 32..44)
    Sector turbineE(-0.4f, 4.0f, Framebuffer::rgba(62, 46, 40), Framebuffer::rgba(28, 20, 18),
                    0.96f, 0.65f, 0.50f, 5, 2);
    turbineE.addWall(Vec2{20.0f, 32.0f}, Vec2{29.0f, 32.0f}, -1, 2);
    turbineE.addWall(Vec2{29.0f, 32.0f}, Vec2{29.0f, 44.0f}, -1, 3);
    turbineE.addWall(Vec2{29.0f, 44.0f}, Vec2{20.0f, 44.0f}, -1, 2);
    turbineE.addWall(Vec2{20.0f, 44.0f}, Vec2{20.0f, 41.0f}, -1, 0);
    turbineE.addWall(Vec2{20.0f, 41.0f}, Vec2{20.0f, 35.0f},  2, 1);
    turbineE.addWall(Vec2{20.0f, 35.0f}, Vec2{20.0f, 32.0f}, -1, 0);
    world.addSector(turbineE);

    doors.emplace_back(5, Vec2{-0.5f, 6.0f},  0.0f, 2.8f, 2.2f, false, "SECURITY DOOR");
    doors.emplace_back(6, Vec2{7.0f, 28.5f},  0.2f, 2.8f, 1.8f, true,  "REACTOR DOOR");

    // Solid Cover Crates (tex = 9)
    entities.push_back({EntityType::Crate, Vec2{4.0f,  7.5f},   0.0f, 1.1f, 1.2f, 9, true});
    entities.push_back({EntityType::Crate, Vec2{10.0f, 7.5f},   0.0f, 1.1f, 1.2f, 9, true});
    entities.push_back({EntityType::Crate, Vec2{19.0f, 4.0f},  -0.4f, 1.2f, 1.3f, 9, true});
    entities.push_back({EntityType::Crate, Vec2{23.0f, 7.0f},  -0.4f, 1.2f, 1.3f, 9, true});
    entities.push_back({EntityType::Crate, Vec2{21.0f, 18.0f}, -0.1f, 1.2f, 1.4f, 9, true});
    entities.push_back({EntityType::Crate, Vec2{1.0f,  36.0f},  0.0f, 1.4f, 1.6f, 9, true});
    entities.push_back({EntityType::Crate, Vec2{13.0f, 36.0f},  0.0f, 1.4f, 1.6f, 9, true});
    entities.push_back({EntityType::Crate, Vec2{7.0f,  40.0f},  0.0f, 1.5f, 1.7f, 9, true});
    entities.push_back({EntityType::Crate, Vec2{-3.0f, 17.5f},  0.2f, 1.1f, 1.2f, 9, true});

    // Pickups & Weapons
    entities.push_back({EntityType::Keycard,    Vec2{-19.0f, 6.5f},   0.7f, 0.7f, 0.7f, 0,  true});
    entities.push_back({EntityType::MachineGun, Vec2{-17.0f, 9.0f},   0.5f, 1.1f, 0.6f, 10, true});
    entities.push_back({EntityType::Shotgun,    Vec2{24.5f,  21.5f},  0.1f, 1.1f, 0.6f, 7,  true});

    entities.push_back({EntityType::AmmoBox, Vec2{-4.0f,  3.0f},  0.0f, 0.8f, 0.7f, 2, true});
    entities.push_back({EntityType::Medkit,  Vec2{-7.0f, 20.5f},  0.2f, 0.8f, 0.7f, 1, true});
    entities.push_back({EntityType::AmmoBox, Vec2{25.5f,  0.5f}, -0.4f, 0.8f, 0.7f, 2, true});
    entities.push_back({EntityType::Medkit,  Vec2{25.5f,  9.5f}, -0.4f, 0.8f, 0.7f, 1, true});
    entities.push_back({EntityType::AmmoBox, Vec2{24.5f, 14.5f}, -0.1f, 0.8f, 0.7f, 2, true});
    entities.push_back({EntityType::AmmoBox, Vec2{12.0f, 16.0f},  0.6f, 0.8f, 0.7f, 2, true});
    entities.push_back({EntityType::Medkit,  Vec2{-12.5f, 38.0f},-0.4f, 0.8f, 0.7f, 1, true});
    entities.push_back({EntityType::AmmoBox, Vec2{26.5f, 38.0f}, -0.4f, 0.8f, 0.7f, 2, true});
    entities.push_back({EntityType::Medkit,  Vec2{2.5f,  53.5f},  0.5f, 0.8f, 0.7f, 1, true});
    entities.push_back({EntityType::AmmoBox, Vec2{11.5f, 53.5f},  0.5f, 0.8f, 0.7f, 2, true});

    // 22 enemies (14 Stalkers + 8 Spitters)
    entities.push_back({EntityType::Enemy,   Vec2{7.0f,  19.0f},  0.2f, 1.1f, 1.6f, 3, true, 105});
    entities.push_back({EntityType::Spitter, Vec2{12.5f, 21.5f},  0.6f, 1.2f, 1.8f, 5, true, 140});
    entities.push_back({EntityType::Enemy,   Vec2{18.0f,  2.0f}, -0.4f, 1.1f, 1.6f, 3, true, 105});
    entities.push_back({EntityType::Enemy,   Vec2{24.0f,  2.0f}, -0.4f, 1.1f, 1.6f, 3, true, 105});
    entities.push_back({EntityType::Spitter, Vec2{25.5f,  7.0f}, -0.4f, 1.2f, 1.8f, 5, true, 145});
    entities.push_back({EntityType::Enemy,   Vec2{19.0f, 16.0f}, -0.1f, 1.1f, 1.6f, 3, true, 110});
    entities.push_back({EntityType::Enemy,   Vec2{24.0f, 16.0f}, -0.1f, 1.1f, 1.6f, 3, true, 110});
    entities.push_back({EntityType::Spitter, Vec2{23.0f, 21.0f}, -0.1f, 1.2f, 1.8f, 5, true, 150});
    entities.push_back({EntityType::Enemy,   Vec2{1.0f,  16.0f},  0.2f, 1.1f, 1.6f, 3, true, 105});
    entities.push_back({EntityType::Spitter, Vec2{-6.5f, 19.0f},  0.2f, 1.2f, 1.8f, 5, true, 140});
    entities.push_back({EntityType::Enemy,   Vec2{-7.0f,  4.0f},  0.0f, 1.1f, 1.6f, 3, true, 110});
    entities.push_back({EntityType::Enemy,   Vec2{-9.5f,  9.0f},  0.0f, 1.1f, 1.6f, 3, true, 110});
    entities.push_back({EntityType::Enemy,   Vec2{-16.0f, 4.0f},  0.3f, 1.1f, 1.6f, 3, true, 120});
    entities.push_back({EntityType::Spitter, Vec2{-19.0f, 9.0f},  0.3f, 1.2f, 1.8f, 5, true, 150});
    entities.push_back({EntityType::Enemy,   Vec2{1.0f,  33.0f},  0.0f, 1.2f, 1.7f, 3, true, 120});
    entities.push_back({EntityType::Enemy,   Vec2{13.0f, 33.0f},  0.0f, 1.2f, 1.7f, 3, true, 120});
    entities.push_back({EntityType::Spitter, Vec2{7.0f,  43.0f},  0.0f, 1.3f, 1.9f, 5, true, 165});
    entities.push_back({EntityType::Enemy,   Vec2{-11.0f, 36.0f},-0.4f, 1.1f, 1.6f, 3, true, 115});
    entities.push_back({EntityType::Spitter, Vec2{-12.0f, 41.0f},-0.4f, 1.2f, 1.8f, 5, true, 150});
    entities.push_back({EntityType::Enemy,   Vec2{24.0f, 36.0f}, -0.4f, 1.1f, 1.6f, 3, true, 115});
    entities.push_back({EntityType::Enemy,   Vec2{4.0f,  52.0f},  0.5f, 1.2f, 1.7f, 3, true, 130});
    entities.push_back({EntityType::Spitter, Vec2{10.0f, 52.0f},  0.5f, 1.3f, 1.9f, 5, true, 180});

    totalEnemies = 22;

    world.buildConnectivityMatrix();

    // Purge Console in Sanctum
    entities.push_back({EntityType::Console, Vec2{7.0f, 54.0f}, 0.5f, 1.6f, 2.2f, 4, true});

    player = Player(Vec2{7.0f, 4.0f}, 1.57f, 1.6f, 0);
    promptText.clear();
    statusMessage = "YO THINGS BROKE - GET DA CREDIT CARD BOI";
    statusMessageTimer = 4.0f;
    damageFlashTimer = 0.0f;
    hitMarkerTimer = 0.0f;
    elapsedTime = 0.0f;
    prevWalkSin = 0.0f;
    kills = 0;
}

void Application::init()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WIN_WIDTH, WIN_HEIGHT, "ABYSS");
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
    if (sectorId >= 0 && sectorId < static_cast<int>(world.sectors.size()))
    {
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

    // Solid cover crates collision
    float crateR = 0.55f;
    for (const auto& e : entities)
    {
        if (!e.active || e.type != EntityType::Crate) continue;
        float dx = pos.x - e.position.x;
        float dy = pos.y - e.position.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        float minDist = radius + crateR;
        if (dist < minDist && dist > 0.0001f)
        {
            float overlap = minDist - dist;
            pos.x += (dx / dist) * overlap;
            pos.y += (dy / dist) * overlap;
        }
    }
}

float Application::castRayWithCrates(const Vec2& origin, const Vec2& dir, float maxDist, const std::vector<bool>& blocked) const
{
    float best = world.castRay(origin, dir, maxDist, blocked);
    const float crateR = 0.52f;
    for (const auto& e : entities)
    {
        if (!e.active || e.type != EntityType::Crate) continue;
        Vec2 oc = e.position - origin;
        float proj = oc.x * dir.x + oc.y * dir.y;
        if (proj <= 0.0f || proj >= best) continue;
        float perpSq = (oc.x * oc.x + oc.y * oc.y) - proj * proj;
        if (perpSq < crateR * crateR)
        {
            float tHit = proj - std::sqrt(crateR * crateR - perpSq);
            if (tHit > 0.05f && tHit < best)
                best = tHit;
        }
    }
    return best;
}

void Application::fireRay(float rayAngle, int damage, float maxDist, float knockback, const std::vector<bool>& blocked)
{
    Vec2 dir{std::cos(rayAngle), std::sin(rayAngle)};
    float wallDist = castRayWithCrates(player.position, dir, maxDist, blocked);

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

        if (forwardDist > 0.2f && forwardDist < bestDist && perpDist <= e.width * 0.58f)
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
        target.alerted = true;
        target.position += dir * knockback;
        int eSec = world.findSector(target.position);
        if (eSec != -1) resolveCollisions(target.position, eSec, 0.5f, blocked);

        hitMarkerTimer = 0.14f;
        sfx.play(sfx.enemyHit);
        if (target.hp <= 0)
        {
            target.active = false;
            kills++;
            statusMessage = (target.type == EntityType::Spitter) ? "GREEN GUY SMOKED" : "GOT ONE";
            statusMessageTimer = 1.4f;
        }
    }
    else if (wallDist < maxDist - 0.1f)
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
        fireRay(player.angle, 55, 2.7f, 0.85f, blocked);
        return;
    }

    if (player.weaponIndex == 1)
    {
        fireRay(player.angle, 38, 65.0f, 0.35f, blocked);
    }
    else if (player.weaponIndex == 2)
    {
        const float spread[] = {-0.10f, -0.06f, -0.02f, 0.02f, 0.06f, 0.10f};
        for (float off : spread)
            fireRay(player.angle + off, 26, 45.0f, 0.30f, blocked);
    }
    else
    {
        float jitter = (std::sin(elapsedTime * 73.0f) * 0.025f);
        fireRay(player.angle + jitter, 24, 65.0f, 0.20f, blocked);
    }

    // gunshot wakes enemies in current or adjacent connected sectors
    for (auto& e : entities)
    {
        if (!e.active || e.alerted) continue;
        if (e.type != EntityType::Enemy && e.type != EntityType::Spitter) continue;
        int eSec = world.findSector(e.position);
        if (eSec == player.currentSector || world.areConnected(player.currentSector, eSec))
            e.alerted = true;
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
                float wallHit = castRayWithCrates(e.position, dir, stepLen + 0.30f, blocked);
                if (wallHit < stepLen + 0.15f)
                {
                    e.active = false;
                    continue;
                }
            }
            e.position += step;
            if ((player.position - e.position).length() < 0.70f)
            {
                e.active = false;
                player.hp = std::max(0, player.hp - 18);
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
            statusMessage = "GOT DA CREDIT CARD BOI";
            statusMessageTimer = 3.0f;
            sfx.play(sfx.pickup);
        }
        else if (e.type == EntityType::Medkit && dist < 1.15f && player.hp < player.maxHp)
        {
            e.active = false;
            player.hp = std::min(player.maxHp, player.hp + 35);
            statusMessage = "HEALED +35 HP";
            statusMessageTimer = 2.0f;
            sfx.play(sfx.pickup);
        }
        else if (e.type == EntityType::AmmoBox && dist < 1.15f)
        {
            e.active = false;
            player.bullets += 16;
            player.shells += 4;
            statusMessage = "BULLETS +16  |  SHELLS +4";
            statusMessageTimer = 2.0f;
            sfx.play(sfx.pickup);
        }
        else if (e.type == EntityType::Shotgun && dist < 1.25f)
        {
            e.active = false;
            player.hasShotgun = true;
            player.shells += 8;
            player.weaponIndex = 2;
            statusMessage = "BIG SHOTGUN [KEY 3]";
            statusMessageTimer = 3.5f;
            sfx.play(sfx.pickup);
        }
        else if (e.type == EntityType::MachineGun && dist < 1.25f)
        {
            e.active = false;
            player.hasMachineGun = true;
            player.bullets += 30;
            player.weaponIndex = 3;
            statusMessage = "BRRRR MACHINE GUN [KEY 4]";
            statusMessageTimer = 3.5f;
            sfx.play(sfx.pickup);
        }
        else if (e.type == EntityType::Console && dist < 3.5f)
        {
            promptText = "[E] ACTIVATE WEIRD TERMINALTHINGY";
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
                hasLOS = (castRayWithCrates(e.position, toPlayer, dist, blocked) >= dist - 0.35f);
            }

            if (hasLOS && !e.alerted)
            {
                e.alerted = true;
                sfx.play(sfx.alert);
            }

            if (hasLOS || (e.alerted && dist < 16.0f))
            {
                if (dist > 0.01f) toPlayer = (player.position - e.position) * (1.0f / dist);
                float moveSpd = (e.type == EntityType::Enemy) ? 4.4f : 2.6f;
                float stopDist = (e.type == EntityType::Enemy) ? 0.95f : 8.5f;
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
                else if (e.type == EntityType::Spitter && dist < 5.0f)
                {
                    e.position -= toPlayer * (moveSpd * 0.75f * dt);
                    int eSec = world.findSector(e.position);
                    if (eSec != -1)
                    {
                        e.z = world.sectors[eSec].floorHeight;
                        resolveCollisions(e.position, eSec, 0.5f, blocked);
                    }
                }

                if (e.type == EntityType::Spitter && hasLOS && e.attackCooldown <= 0.0f)
                {
                    Entity bolt;
                    bolt.type = EntityType::Projectile;
                    bolt.position = e.position + toPlayer * 0.6f;
                    bolt.z = e.z + 0.85f;
                    bolt.width = 0.42f;
                    bolt.height = 0.42f;
                    bolt.textureId = 6;
                    bolt.velocity = toPlayer * 13.0f;
                    spawned.push_back(bolt);
                    e.attackCooldown = 1.45f;
                }
            }

            if (dist < 1.3f && e.attackCooldown <= 0.0f)
            {
                player.hp = std::max(0, player.hp - 20);
                e.attackCooldown = 0.60f;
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
    sfx.updateAmbient();

    if (IsKeyPressed(KEY_F11) || (IsKeyDown(KEY_LEFT_ALT) && IsKeyPressed(KEY_ENTER)))
        ToggleBorderlessWindowed();

    if (state == GameState::Title)
    {
        elapsedTime += dt;
        world.sectors[1].lightR = 0.78f + 0.22f * std::sin(elapsedTime * 9.0f);
        bool enterStart = IsKeyPressed(KEY_ENTER) && !IsKeyDown(KEY_LEFT_ALT);
        if (enterStart || IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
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

    // animated sector lights
    float pulse = 0.5f + 0.5f * std::sin(elapsedTime * 5.0f);
    world.sectors[1].lightR = 0.65f + 0.45f * pulse;
    world.sectors[1].lightG = 0.35f + 0.15f * pulse;
    world.sectors[7].lightG = (std::sin(elapsedTime * 9.0f) > 0.85f) ? 0.55f : 0.96f;
    world.sectors[2].lightB = 0.90f + 0.18f * std::sin(elapsedTime * 2.5f);

    std::vector<bool> blocked = getBlockedSectors();

    if (IsCursorHidden())
    {
        player.update(dt);

        // footsteps
        if (player.walkTimer > 0.0f)
        {
            float sNow = std::sin(player.walkTimer);
            if (prevWalkSin <= 0.0f && sNow > 0.0f)
                sfx.play(sfx.step);
            prevWalkSin = sNow;
        }
        else
        {
            prevWalkSin = 0.0f;
        }

        if (IsKeyPressed(KEY_ONE)) player.weaponIndex = 0;
        if (IsKeyPressed(KEY_TWO)) player.weaponIndex = 1;
        if (IsKeyPressed(KEY_THREE) && player.hasShotgun) player.weaponIndex = 2;
        if (IsKeyPressed(KEY_FOUR) && player.hasMachineGun) player.weaponIndex = 3;

        bool trigger = (player.weaponIndex == 3)
                     ? IsMouseButtonDown(MOUSE_BUTTON_LEFT)
                     : IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        if (trigger && player.shootTimer <= 0.0f)
        {
            if (player.weaponIndex == 0)
            {
                player.shootTimer = 0.30f;
                sfx.play(sfx.swing);
                handleShooting(blocked);
            }
            else if (player.weaponIndex == 1 && player.bullets > 0)
            {
                player.bullets--;
                player.shootTimer = 0.22f;
                player.screenShake = 2.0f;
                sfx.play(sfx.shoot);
                handleShooting(blocked);
            }
            else if (player.weaponIndex == 2 && player.shells > 0)
            {
                player.shells--;
                player.shootTimer = 0.48f;
                player.screenShake = 5.5f;
                sfx.play(sfx.shotgun);
                handleShooting(blocked);
            }
            else if (player.weaponIndex == 3 && player.bullets > 0)
            {
                player.bullets--;
                player.shootTimer = 0.10f;
                player.screenShake = 1.8f;
                sfx.play(sfx.mg);
                handleShooting(blocked);
            }
        }
    }

    promptText.clear();
    for (auto& d : doors)
    {
        d.update(dt);
        world.sectors[d.sectorId].ceilingHeight = d.currentCeil;

        float doorDist = (player.position - d.center).length();
        if (!d.isOpen && !d.isOpening && doorDist < 4.8f)
        {
            if (d.requiresKeycard && !player.hasKeycard)
            {
                promptText = d.label + " LOCKED - NEED DA CREDIT CARD";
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
    int w = GetScreenWidth();
    int h = GetScreenHeight();
    float uiScale = static_cast<float>(h) / 540.0f;

    float bobX = std::cos(player.walkTimer) * 12.0f * uiScale;
    float bobY = std::abs(std::sin(player.walkTimer)) * 10.0f * uiScale;

    int wIdx = std::clamp(player.weaponIndex, 0, 3);
    if (textures.hasWeaponTex[wIdx])
    {
        Rectangle src{};
        float scale = 2.1f;

        if (wIdx == 0) // weapon_crowbar.png (PICK1)
        {
            if (player.shootTimer > 0.18f) src = {97, 180, 207, 157};
            else if (player.shootTimer > 0.06f) src = {318, 180, 70, 157};
            else src = {60, 0, 125, 148};
            scale = 1.75f;
        }
        else if (wIdx == 1) // weapon_pistol.png (PIST1)
        {
            if (player.shootTimer > 0.14f) src = {20, 140, 105, 151};
            else if (player.shootTimer > 0.06f) src = {142, 140, 115, 151};
            else src = {25, 20, 77, 105};
            scale = 2.1f;
        }
        else if (wIdx == 2) // weapon_shotgun.png (Sgun)
        {
            if (player.shootTimer > 0.36f) src = {254, 0, 136, 130};
            else if (player.shootTimer > 0.22f) src = {114, 8, 140, 122};
            else if (player.shootTimer > 0.10f) src = {390, 0, 105, 130};
            else src = {20, 18, 92, 110};
            scale = 2.3f;
        }
        else // weapon_mg.png (MCGUN1)
        {
            if (player.shootTimer > 0.05f) src = {234, 24, 232, 106};
            else if (player.shootTimer > 0.01f) src = {0, 148, 248, 132};
            else src = {0, 45, 226, 85};
            scale = 1.65f;
        }

        scale *= uiScale;
        float dstW = src.width * scale;
        float dstH = src.height * scale;
        float recoilKick = (player.shootTimer > 0.0f) ? (10.0f * uiScale) : 0.0f;

        Rectangle dst = {
            w * 0.5f - dstW * 0.5f + bobX,
            h - dstH + bobY + recoilKick + 10.0f * uiScale,
            dstW,
            dstH
        };
        DrawTexturePro(textures.weaponTex[wIdx], src, dst, {0.0f, 0.0f}, 0.0f, WHITE);
        return;
    }

    // fallback shapes when weapon PNGs are missing
    float recoilY = (player.shootTimer > 0.0f) ? (20.0f * uiScale) : 0.0f;
    int gx = static_cast<int>(w * 0.5f + bobX);
    int gy = static_cast<int>(h - 135.0f * uiScale + bobY + recoilY);

    if (wIdx == 0)
    {
        DrawRectangle(gx - 12, gy - 35, 16, 130, Color{110, 115, 125, 255});
        DrawRectangle(gx - 12, gy - 45, 36, 14, Color{200, 60, 40, 255});
    }
    else if (wIdx == 1)
    {
        DrawRectangle(gx - 18, gy - 20, 36, 90, Color{70, 75, 85, 255});
        DrawRectangle(gx - 12, gy + 50, 24, 70, Color{35, 35, 40, 255});
    }
    else if (wIdx == 2)
    {
        DrawRectangle(gx - 30, gy - 35, 60, 100, Color{60, 65, 72, 255});
        DrawRectangle(gx - 22, gy + 45, 44, 80, Color{95, 55, 30, 255});
    }
    else
    {
        DrawRectangle(gx - 35, gy - 25, 70, 95, Color{55, 62, 68, 255});
        DrawRectangle(gx - 14, gy - 35, 28, 18, Color{85, 95, 105, 255});
    }

    if (player.shootTimer > 0.06f && wIdx > 0)
    {
        DrawCircle(gx, gy - 48, (wIdx == 2) ? 36.0f : 22.0f, Color{255, 200, 30, 220});
        DrawCircle(gx, gy - 48, 12.0f, Color{255, 255, 210, 255});
    }
}

void Application::drawGameHUD()
{
    int w = GetScreenWidth();
    int h = GetScreenHeight();

    const char* secNames[] = {
        "Spawn Room",
        "Red Strobe Hallway",
        "Big Reactor Room",
        "Security Desk",
        "Terminal Room",
        "Security Door",
        "Reactor Door",
        "Green Toxic Pit",
        "Med-Bay Loop",
        "Sniper Catwalk",
        "Server Closet",
        "Armory Storage",
        "Cold Room",
        "Hot Turbine Room"
    };
    int sId = std::clamp(player.currentSector, 0, 13);
    DrawText(secNames[sId], 14, 14, 20, RAYWHITE);

    const char* objective = "objective: get da credit card boi (west -> server closet)";
    if (player.hasKeycard && !doors[1].isOpen)
        objective = "objective: unlock reactor door (north hallway)";
    else if (doors[1].isOpen)
        objective = "objective: activate weird terminalthingy (north reactor)";
    DrawText(objective, 14, 38, 16, SKYBLUE);

    int aliveEnemies = 0;
    for (const auto& e : entities)
    {
        if (e.active && (e.type == EntityType::Enemy || e.type == EntityType::Spitter))
            aliveEnemies++;
    }
    DrawText(("objective: kill the bitches (" + std::to_string(aliveEnemies) + " left)").c_str(), 14, 58, 15, LIGHTGRAY);

    if (statusMessageTimer > 0.0f && !statusMessage.empty())
    {
        int sw = MeasureText(statusMessage.c_str(), 20);
        DrawRectangle(w / 2 - sw / 2 - 14, 82, sw + 28, 30, Color{10, 15, 22, 200});
        DrawText(statusMessage.c_str(), w / 2 - sw / 2, 87, 20, GOLD);
    }

    if (!promptText.empty())
    {
        int pw = MeasureText(promptText.c_str(), 20);
        DrawRectangle(w / 2 - pw / 2 - 12, h / 2 + 50, pw + 24, 34, Color{15, 20, 25, 210});
        DrawRectangleLines(w / 2 - pw / 2 - 12, h / 2 + 50, pw + 24, 34, ORANGE);
        DrawText(promptText.c_str(), w / 2 - pw / 2, h / 2 + 57, 20, YELLOW);
    }

    Color hpCol = (player.hp > 50) ? GREEN : ((player.hp > 25) ? ORANGE : RED);
    DrawText(("HP: " + std::to_string(player.hp)).c_str(), 20, h - 78, 24, hpCol);

    if (player.weaponIndex == 0)
        DrawText("CROWBAR (BONK)", 20, h - 46, 20, LIGHTGRAY);
    else if (player.weaponIndex == 1)
        DrawText(("PISTOL: " + std::to_string(player.bullets)).c_str(), 20, h - 46, 22, YELLOW);
    else if (player.weaponIndex == 2)
        DrawText(("SHOTGUN: " + std::to_string(player.shells)).c_str(), 20, h - 46, 22, ORANGE);
    else
        DrawText(("PULSE MG: " + std::to_string(player.bullets)).c_str(), 20, h - 46, 22, SKYBLUE);

    std::string slots = "[1] CROWBAR  [2] PISTOL";
    if (player.hasShotgun) slots += "  [3] SHOTTY";
    if (player.hasMachineGun) slots += "  [4] BRRR MG";
    DrawText(slots.c_str(), 20, h - 102, 13, LIGHTGRAY);

    if (player.hasKeycard)
    {
        DrawRectangle(195, h - 77, 125, 24, Color{20, 80, 160, 220});
        DrawRectangleLines(195, h - 77, 125, 24, SKYBLUE);
        DrawText("CREDIT CARD", 205, h - 73, 15, RAYWHITE);
    }
}

void Application::drawMinimap()
{
    int rx = GetScreenWidth() - 175;
    int ry = 15;
    int rw = 160;
    int rh = 185;
    DrawRectangle(rx, ry, rw, rh, Color{10, 15, 20, 220});
    DrawRectangleLines(rx, ry, rw, rh, DARKGRAY);

    float s = 2.6f;
    float offX = rx + 69.6f;
    float offY = ry + 14.0f;

    for (size_t i = 0; i < world.sectors.size(); ++i)
    {
        bool isDoorSec = false;
        Color doorCol = ORANGE;
        for (const auto& d : doors)
        {
            if (static_cast<int>(i) == d.sectorId)
            {
                isDoorSec = true;
                doorCol = d.isOpen ? GREEN : ORANGE;
                break;
            }
        }
        for (const auto& w : world.sectors[i].walls)
        {
            Color col = isDoorSec ? doorCol
                      : ((w.portalSector >= 0) ? Color{50, 200, 255, 200} : Color{160, 160, 160, 255});
            DrawLine(static_cast<int>(offX + w.p0.x * s), static_cast<int>(offY + (58.0f - w.p0.y) * s),
                     static_cast<int>(offX + w.p1.x * s), static_cast<int>(offY + (58.0f - w.p1.y) * s), col);
        }
    }

    for (const auto& e : entities)
    {
        if (!e.active || e.type == EntityType::Projectile || e.type == EntityType::Spark || e.type == EntityType::Crate)
            continue;
        Color ecol = (e.type == EntityType::Enemy || e.type == EntityType::Spitter) ? RED
                   : ((e.type == EntityType::Keycard || e.type == EntityType::Console) ? SKYBLUE
                   : ((e.type == EntityType::Shotgun || e.type == EntityType::MachineGun) ? GOLD : GREEN));
        DrawCircle(static_cast<int>(offX + e.position.x * s),
                   static_cast<int>(offY + (58.0f - e.position.y) * s), 2, ecol);
    }

    int px = static_cast<int>(offX + player.position.x * s);
    int py = static_cast<int>(offY + (58.0f - player.position.y) * s);
    DrawCircle(px, py, 3, YELLOW);
    DrawLine(px, py,
             px + static_cast<int>(std::cos(player.angle) * 7.0f),
             py - static_cast<int>(std::sin(player.angle) * 7.0f), YELLOW);
}

void Application::drawTitleOverlay()
{
    int w = GetScreenWidth();
    int h = GetScreenHeight();
    int cx = w / 2;
    int cy = h / 2;

    DrawRectangle(0, 0, w, h, Color{6, 10, 14, 195});
    DrawRectangleLines(60, 45, w - 120, h - 90, Color{60, 180, 220, 160});

    const char* title = "ABYSS";
    int tw = MeasureText(title, 64);
    DrawText(title, cx - tw / 2, cy - 185, 64, SKYBLUE);

    const char* sub = "totally not half life 3";
    int sw = MeasureText(sub, 20);
    DrawText(sub, cx - sw / 2, cy - 108, 20, GOLD);

    int bx = cx - 320;
    DrawText("WHAT TO DO:", bx, cy - 50, 18, RAYWHITE);
    DrawText("- clear out 14 sketchy rooms & kill the bitches.", bx, cy - 22, 16, LIGHTGRAY);
    DrawText("- grab da shotgun (east) and mg + credit card boi (west).", bx, cy + 2, 16, LIGHTGRAY);
    DrawText("- open reactor door and activate weird terminalthingy.", bx, cy + 26, 16, LIGHTGRAY);

    const char* ctrl = "CONTROLS:  WASD move  |  SHIFT run  |  MOUSE aim  |  LMB shoot  |  E use  |  1-4 guns  |  F11 fullscreen";
    int cw = MeasureText(ctrl, 14);
    DrawText(ctrl, cx - cw / 2, cy + 85, 14, Color{150, 210, 170, 255});

    if (static_cast<int>(elapsedTime * 2.0f) % 2 == 0)
    {
        const char* startTxt = "[ CLICK OR PRESS ENTER TO PLAY ]";
        int stw = MeasureText(startTxt, 24);
        DrawText(startTxt, cx - stw / 2, cy + 145, 24, YELLOW);
    }
}

void Application::drawEndOverlay()
{
    int w = GetScreenWidth();
    int h = GetScreenHeight();

    DrawRectangle(0, 0, w, h, Color{0, 0, 0, 195});
    const char* title = (state == GameState::Won) ? "CONGRATS, U BEAT HALF LIFE 3!" : "U DIED LOL";
    Color titleCol = (state == GameState::Won) ? GREEN : RED;
    int tw = MeasureText(title, 34);
    DrawText(title, w / 2 - tw / 2, h / 2 - 60, 34, titleCol);

    int mins = static_cast<int>(elapsedTime) / 60;
    int secs = static_cast<int>(elapsedTime) % 60;
    char stats[96];
    std::snprintf(stats, sizeof(stats), "TIME: %02d:%02d   |   KILLS: %d / %d   |   HP: %d",
                  mins, secs, kills, totalEnemies, player.hp);
    int stw = MeasureText(stats, 20);
    DrawText(stats, w / 2 - stw / 2, h / 2 - 8, 20, GOLD);

    const char* sub = "[R] play again  |  [ESC] quit";
    int sw = MeasureText(sub, 20);
    DrawText(sub, w / 2 - sw / 2, h / 2 + 38, 20, LIGHTGRAY);
}

void Application::render()
{
    renderer.render(framebuffer, world, textures, entities, player);
    UpdateTexture(texture, framebuffer.pixels.data());

    int w = GetScreenWidth();
    int h = GetScreenHeight();
    Rectangle src = {0.0f, 0.0f, (float)FB_WIDTH, (float)FB_HEIGHT};
    Rectangle dst = {0.0f, 0.0f, (float)w, (float)h};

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
            DrawRectangle(0, 0, w, h, Color{200, 20, 20, alpha});
        }
        else if (player.hp > 0 && player.hp <= 30)
        {
            unsigned char pulse = static_cast<unsigned char>(28.0f + 22.0f * std::sin(elapsedTime * 6.0f));
            DrawRectangle(0, 0, w, h, Color{180, 10, 10, pulse});
        }

        int cx = w / 2;
        int cy = h / 2;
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
        DrawFPS(w - 80, h - 30);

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
        textures.shutdown();
        UnloadTexture(texture);
        CloseWindow();
        isInitialized = false;
    }
}
