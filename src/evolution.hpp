#pragma once
// ============================================================================
// SUBQG - GENESIS FLIGHT V17: Multi-Stage Cosmic Evolution Model
// Galaxy -> Star -> Planet evolutionary state machines driven by the live
// SubQG energy integral [B] + explicitly labeled extension rules [C]/[D].
// ============================================================================

#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
#include <algorithm>

namespace cosmos {

// Concrete documented integer sector bounds (matches +32768 hash offset in gameplay::sector_hash)
static constexpr int SECTOR_COORD_MIN = -32767;
static constexpr int SECTOR_COORD_MAX =  32767;
static constexpr size_t MAX_EVOLUTION_EVENTS = 512;

static inline int clamp_sector_coord(int v) {
    if (v < SECTOR_COORD_MIN) return SECTOR_COORD_MIN;
    if (v > SECTOR_COORD_MAX) return SECTOR_COORD_MAX;
    return v;
}

enum class GalaxyStage { OVERDENSITY = 0, PROTOSTRUCTURE = 1, EMERGING_GALAXY = 2, MATURE_GALAXY = 3 };
enum class StarStage   { GAS_CORE = 0,    COLLAPSING = 1,     PROTOSTAR = 2,       ACTIVE_STAR = 3 };
enum class PlanetStage { DUST_RESERVOIR = 0, CLUMPING = 1,    PROTOPLANET = 2,     ACTIVE_PLANET = 3 };

static inline const char* galaxy_stage_label(GalaxyStage s) {
    switch (s) {
        case GalaxyStage::OVERDENSITY:     return "VERDICHTUNG";
        case GalaxyStage::PROTOSTRUCTURE:  return "PROTOSTRUKTUR";
        case GalaxyStage::EMERGING_GALAXY: return "ENTSTEHENDE_GALAXIE";
        case GalaxyStage::MATURE_GALAXY:   return "ENTWICKELTE_GALAXIE";
    }
    return "?";
}
static inline const char* star_stage_label(StarStage s) {
    switch (s) {
        case StarStage::GAS_CORE:    return "GASANSAMMLUNG";
        case StarStage::COLLAPSING:  return "KOLLAPS";
        case StarStage::PROTOSTAR:   return "PROTOSTERN";
        case StarStage::ACTIVE_STAR: return "AKTIVER_STERN";
    }
    return "?";
}
static inline const char* planet_stage_label(PlanetStage s) {
    switch (s) {
        case PlanetStage::DUST_RESERVOIR: return "STAUBRESERVOIR";
        case PlanetStage::CLUMPING:       return "VERKLUMPUNG";
        case PlanetStage::PROTOPLANET:    return "PROTOPLANET";
        case PlanetStage::ACTIVE_PLANET:  return "AKTIVER_PLANET";
    }
    return "?";
}

struct EvolutionEvent {
    int eventId = 0;
    double cosmicTime = 0.0;
    std::string kind;        // GALAXY_STAGE, STAR_STAGE, PLANET_STAGE
    std::string targetId;    // stable ID
    std::string fromStage;
    std::string toStage;
    double subqgEnergy = 0.0;
    double contractionPct = 0.0;
    std::string originTag;   // [C] SUBQG_EVOLUTION_EXT
};

struct EvolvingObject {
    std::string id;
    std::string parentId;
    int objKind = 0;         // 0=GALAXY, 1=STAR, 2=PLANET
    int stage = 0;           // cast to GalaxyStage / StarStage / PlanetStage
    double progress = 0.0;   // accumulated SubQG-coupled growth integral
    double bornAtTime = 0.0;
    double massParam = 1.0;
    double radiusParam = 10.0;
    double luminosityParam = 1.0;
    bool reachable = false;
};

struct CosmicEvolutionEngine {
    double subqgEnergyIntegral = 0.0;
    double couplingStrength = 1.0; // 0.0 = neutralized control test!
    int nextEventId = 1;
    std::vector<EvolvingObject> objects;
    std::vector<EvolutionEvent> events;

    void reset() {
        subqgEnergyIntegral = 0.0;
        nextEventId = 1;
        objects.clear();
        events.clear();
        // Seed one actively evolving cosmic chain (explicitly labeled [C] extension!)
        objects.push_back({"EVO-GAL-04", "UNIVERSE",   0, 0, 0.0, 0.0, 1.0,  520.0, 1.0, false});
        objects.push_back({"EVO-STAR-04","EVO-GAL-04", 1, 0, 0.0, 0.0, 0.85,  18.0, 0.25, false});
        objects.push_back({"EVO-PL-04A", "EVO-STAR-04",2, 0, 0.0, 0.0, 0.55,   9.5, 0.0, false});
    }

    void record_event(double cosmicTime, const std::string& kind, const std::string& targetId,
                      const std::string& fromS, const std::string& toS, double eSub, double cPct) {
        if (events.size() >= MAX_EVOLUTION_EVENTS) events.erase(events.begin());
        events.push_back({nextEventId++, cosmicTime, kind, targetId, fromS, toS, eSub, cPct, "[C] SUBQG_EVOLUTION_EXT"});
    }

    // Step evolution using LIVE SubQG total energy & contraction percent.
    // Returns number of stage transitions that occurred this step.
    int step(double dtC, double cosmicTime, double subqgTotalEnergy, double contractionPct) {
        if (dtC <= 0.0 || !std::isfinite(dtC) || couplingStrength <= 0.0) return 0;
        double eEff = std::max(0.0, subqgTotalEnergy) * couplingStrength;
        if (eEff <= 1e-12) return 0;
        // Contraction factor boosts nucleation modestly (bounded [1.0, 1.6])
        double cBoost = 1.0 + std::min(0.6, std::max(0.0, contractionPct) * 0.02);
        double dI = eEff * cBoost * dtC;
        subqgEnergyIntegral += dI;

        int transitions = 0;
        // Stage thresholds (in SubQG energy-time integral units [C])
        static const double galTh[3]  = {12.0, 32.0, 64.0};
        static const double starTh[3] = {18.0, 42.0, 76.0};
        static const double plTh[3]   = {28.0, 58.0, 96.0};

        for (auto& o : objects) {
            if (o.stage >= 3) continue;
            // Parent must reach stage >= 2 before child advances past stage 0
            if (!o.parentId.empty() && o.parentId != "UNIVERSE") {
                bool parentReady = false;
                for (const auto& p : objects) if (p.id == o.parentId && p.stage >= 2) parentReady = true;
                if (!parentReady) continue;
            }
            o.progress += dI;
            const double* th = (o.objKind == 0) ? galTh : (o.objKind == 1 ? starTh : plTh);
            while (o.stage < 3 && o.progress >= th[o.stage]) {
                int oldS = o.stage;
                o.stage++;
                o.bornAtTime = cosmicTime;
                if (o.objKind == 0) {
                    o.reachable = (o.stage >= 2);
                    record_event(cosmicTime, "GALAXY_STAGE", o.id,
                                 galaxy_stage_label((GalaxyStage)oldS),
                                 galaxy_stage_label((GalaxyStage)o.stage), eEff, contractionPct);
                } else if (o.objKind == 1) {
                    o.luminosityParam = 0.25 + 0.25 * o.stage;
                    o.radiusParam = 10.0 + 2.8 * o.stage;
                    o.reachable = (o.stage >= 2);
                    record_event(cosmicTime, "STAR_STAGE", o.id,
                                 star_stage_label((StarStage)oldS),
                                 star_stage_label((StarStage)o.stage), eEff, contractionPct);
                } else {
                    o.massParam = 0.15 + 0.20 * o.stage;
                    o.radiusParam = 3.5 + 2.2 * o.stage;
                    o.reachable = (o.stage >= 2);
                    record_event(cosmicTime, "PLANET_STAGE", o.id,
                                 planet_stage_label((PlanetStage)oldS),
                                 planet_stage_label((PlanetStage)o.stage), eEff, contractionPct);
                }
                ++transitions;
            }
        }
        return transitions;
    }
};

} // namespace cosmos
