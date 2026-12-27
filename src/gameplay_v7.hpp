#pragma once
// ============================================================================
// SUBQG - GENESIS FLIGHT V7: Gameplay, Combat, Missions & Sector Streaming
// Pure C++20 module included by src/main.kr (zero external dependencies)
// ============================================================================

#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <iomanip>

namespace v7 {

// Exact algebraic formula from H:\sub-quanten-gravitation-1.0.0\src\modules\subqg_emergent_gravity_darkmatter.mjs
// Single-dominant-attractor radial crossover (g * mu(g/a0) = gN). NOT a multi-body solver by itself!
static inline double emergent_gravity_accel(double gm, double r, double a0) {
    if (gm <= 0.0 || r <= 1e-6 || a0 <= 0.0) return 0.0;
    double gN = gm / (r * r);
    double gN2 = gN * gN;
    return std::sqrt(0.5 * gN2 + std::sqrt(0.25 * gN2 * gN2 + gN2 * a0 * a0));
}

// Continuous swept segment [p0 -> p1] vs sphere (center, radius) collision test.
// Prevents fast projectiles from tunneling through ships/asteroids.
static inline bool swept_sphere_hit(
    double p0x, double p0y, double p0z,
    double p1x, double p1y, double p1z,
    double cx,  double cy,  double cz,
    double radius,
    double* outT = nullptr
) {
    double dx = p1x - p0x, dy = p1y - p0y, dz = p1z - p0z;
    double fx = p0x - cx,  fy = p0y - cy,  fz = p0z - cz;
    double len2 = dx*dx + dy*dy + dz*dz;
    double t = 0.0;
    if (len2 > 1e-12) {
        t = -(fx*dx + fy*dy + fz*dz) / len2;
        if (t < 0.0) t = 0.0;
        if (t > 1.0) t = 1.0;
    }
    double qx = p0x + t*dx - cx;
    double qy = p0y + t*dy - cy;
    double qz = p0z + t*dz - cz;
    if (outT) *outT = t;
    return (qx*qx + qy*qy + qz*qz) <= (radius * radius);
}

// Deterministic 32-bit hash for practically unlimited integer sectors (sx, sy, sz)
static inline uint32_t sector_hash(int worldSeed, int sx, int sy, int sz) {
    uint32_t h = (uint32_t)worldSeed * 747796405u + 2891336453u;
    h ^= (uint32_t)(sx + 32768) * 2246822519u; h = (h << 13) | (h >> 19);
    h ^= (uint32_t)(sy + 32768) * 3266489917u; h = (h << 17) | (h >> 15);
    h ^= (uint32_t)(sz + 32768) * 668265263u;  h = (h << 11) | (h >> 21);
    h ^= h >> 15; h *= 2246822519u; h ^= h >> 13;
    return h;
}

struct SectorRecord {
    int sx = 0, sy = 0, sz = 0;
    std::string id;       // e.g. "SEC(0,0,0)"
    std::string name;     // e.g. "NGC-SQG-01" or "REG-S1-0-0"
    std::string galType;  // SPIRAL, RING_STARBURST, DWARF_IRREGULAR
    uint32_t seed = 42;
    int planetCount = 3;
    bool visited = false;
    bool isEmergentEvent = false;
    double centerX = 0.0, centerY = 0.0, centerZ = 0.0;
    double radius = 700.0;
};

static inline SectorRecord make_sector_record(int worldSeed, int sx, int sy, int sz, bool emergent = false) {
    SectorRecord r;
    r.sx = sx; r.sy = sy; r.sz = sz;
    r.seed = sector_hash(worldSeed, sx, sy, sz);
    r.id = "SEC(" + std::to_string(sx) + "," + std::to_string(sy) + "," + std::to_string(sz) + ")";
    r.isEmergentEvent = emergent;
    static const char* types[3] = {"SPIRAL", "RING_STARBURST", "DWARF_IRREGULAR"};
    r.galType = types[r.seed % 3];
    r.planetCount = 1 + (int)((r.seed >> 3) % 5); // 1..5 varied planets
    std::ostringstream nm;
    nm << (emergent ? "EMRG-" : "REG-") << std::uppercase << std::hex << (r.seed & 0xFFFFu);
    r.name = nm.str();
    r.radius = 520.0 + (double)((r.seed >> 8) % 380);
    // Sector spacing = 4200 units (float64 safe up to ~1e6 sectors!)
    r.centerX = sx * 4200.0;
    r.centerY = sy * 1800.0;
    r.centerZ = -2400.0 + sz * 4200.0;
    return r;
}

enum class EnemyType { INTERCEPTOR = 0, HEAVY_CORVETTE = 1 };
enum class AIState { PATROL = 0, DETECTED = 1, PURSUE = 2, ATTACK = 3, RETREAT = 4, DESTROYED = 5 };

struct EnemyShip {
    std::string id;
    std::string name;
    EnemyType type = EnemyType::INTERCEPTOR;
    AIState state = AIState::PATROL;
    int galaxyIdx = 0;
    double px=0, py=0, pz=0;
    double vx=0, vy=0, vz=0;
    double fx=0, fy=0, fz=-1; // facing unit vector
    double homeX=0, homeY=0, homeZ=0;
    double hull=55, maxHull=55, shield=25, maxShield=25;
    double hitRadius=3.6;
    double detectRange=240.0, attackRange=150.0, minRange=28.0;
    double maxSpeed=42.0, thrust=28.0;
    double fireCooldown=0.0, fireInterval=1.1, boltDamage=7.0;
    double hitFlash=0.0, patrolPhase=0.0;
    bool destroyed=false;
};

struct Projectile {
    bool active = false;
    int ownerId = -1; // -1 = player, >= 0 = enemy index
    double px=0, py=0, pz=0;
    double vx=0, vy=0, vz=0;
    double life=0.0, maxLife=2.2;
    double damage=18.0;
    double radius=1.2;
    bool affectedByGravity = true;
};

struct ScanRecord {
    std::string bodyId;
    std::string bodyName;
    std::string planetType;
    double radius = 0.0;
    double gm = 0.0;
    double orbitRadius = 0.0;
    double localFieldMag = 0.0;
    std::string sourceNote; // explicit [C]/[D]/[E] label
};

enum class MissionType { RESEARCH = 0, COMBAT = 1, COMBINED = 2, SALVAGE = 3 };
enum class MissionStatus { AVAILABLE = 0, ACTIVE = 1, COMPLETED = 2, FAILED = 3 };

struct Mission {
    std::string id;
    std::string title;
    std::string desc;
    MissionType type = MissionType::RESEARCH;
    MissionStatus status = MissionStatus::AVAILABLE;
    std::string targetId;     // bodyId, enemyId, or sectorId
    int rewardCredits = 250;
    int progress = 0;
    int goal = 1;
};

struct Upgrades {
    double hullBonus=0,shieldBonus=0;
    int hullLvl = 0;     // +25 maxHull each
    int shieldLvl = 0;   // +25 maxShield each
    int weaponLvl = 0;   // +40% dmg each
    int scannerLvl = 0;  // +35% scanRange each

    double max_hull()    const { return 100.0 + hullBonus + hullLvl * 25.0; }
    double max_shield()  const { return 60.0 + shieldBonus + shieldLvl * 25.0; }
    double weapon_dmg()  const { return 22.0  * (1.0 + weaponLvl * 0.40); }
    double scan_range()  const { return 65.0  * (1.0 + scannerLvl * 0.35); }
    int upgrade_cost(int kind) const {
        if (kind == 0) return 150 + hullLvl * 100;
        if (kind == 1) return 180 + shieldLvl * 110;
        if (kind == 2) return 200 + weaponLvl * 130;
        return 140 + scannerLvl * 90;
    }
};

struct ExplosionFX {
    bool active = false;
    double px=0, py=0, pz=0;
    double age=0.0, duration=0.85;
    double scale=1.0;
};

struct HitMarker {
    double timer = 0.0;
    bool isKill = false;
};

// Default V7 mission list (all linked to real reachable targets!)
static inline std::vector<Mission> make_default_missions() {
    std::vector<Mission> ms;
    ms.push_back({"M-01", "PLANETENSCAN: TERRAN-I", "Fliege zu TERRAN-I und scanne den Planeten [B]", MissionType::RESEARCH, MissionStatus::ACTIVE, "PL-01-1", 250, 0, 1});
    ms.push_back({"M-02", "RAIDER ABFANGEN", "Zerstoere 2 feindliche Raider nahe HELIOS-SQG", MissionType::COMBAT, MissionStatus::AVAILABLE, "GAL-01", 400, 0, 2});
    ms.push_back({"M-03", "VELA-EXPEDITION", "Besuche GAL-02 (VELA-PRIME) und scanne KRYO-II", MissionType::COMBINED, MissionStatus::AVAILABLE, "PL-02-2", 650, 0, 1});
    ms.push_back({"M-04", "SCHWERE KORVETTE", "Zerstoere die Korvette IRON-VANGUARD", MissionType::COMBAT, MissionStatus::AVAILABLE, "EN-HEAVY-01", 550, 0, 1});
    return ms;
}

static inline const char* ai_state_label(AIState s) {
    switch (s) {
        case AIState::PATROL:    return "PATROUILLE";
        case AIState::DETECTED:  return "ERKANNT";
        case AIState::PURSUE:    return "VERFOLGUNG";
        case AIState::ATTACK:    return "ANGRIFF";
        case AIState::RETREAT:   return "RUECKZUG";
        case AIState::DESTROYED: return "ZERSTOERT";
    }
    return "?";
}

} // namespace v7
