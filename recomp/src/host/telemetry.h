#pragma once
#include <algorithm>
#include <cstdint>
#include <cstring>

// Live Hyper Duel (Sega Saturn, T-1809G) game state read from High Work RAM
// (0x06000000, big-endian) every frame for M2 ShotTriggers-style functional side gadgets.
//
// Verified RAM offsets (live Saturn Mode & Arcade Mode WRAM dumps from GAME.BIN):
//   0x060C929E (u16): Game Mode (1 = Saturn Mode, 0 = Arcade Mode)
//   0x060C92AC (u16): Selected Pilot / Buster Gear Unit
//                     (0 = BG01-G Keith Spader, 1 = BG02-G Lisa Rowland, 2 = BG03-M Dr. B. Lloyd)
//   0x060C92E8 (u32): Credits remaining
//   0x060C9308 (u32): 1P Score
//   0x060C9310 (u32): Hi-Score (default 100,000)
//   0x060C9328 (u32): 1P Reserve Units / Lives
//   0x060C932C (u32): Special / Buster Gauge (0..120+)
//   0x060C293E (u16): Buster Gear Transformation Form (0 = Fighter Form, 1 = Armor Form)
//   0x060C9474 (u32): Current Stage (1..8)
//   0x060C94B0 (u32): Stage Frame Counter (60 Hz)
struct GameTelemetry {
    static constexpr int kHistLen = 32;

    bool valid = false;
    bool saturn_mode = true;        // true = Saturn Mode, false = Arcade Mode
    int lives = 2;                  // 0..9 reserve Buster Gear units
    int credits = 2;                // 0..9 credits remaining
    int weapon = 0;                 // 0 = Fighter Form, 1 = Armor Form (Buster Gear)
    int weapon_level = 0;           // 0..2 charge tier (Standard / Ready / Max Buster)
    uint8_t weapon_mask = 0x03;     // Fighter + Armor always available
    int speed = 0;                  // Pilot / Unit ID: 0=Keith (BG01-G), 1=Lisa (BG02-G), 2=Lloyd (BG03-M)
    int craw = 2;                   // 0..3 active Tracer Squad support units
    bool overweapon_active = false; // Buster Gauge charged / ready
    float overweapon_energy = 0.0f; // 0..1 Buster Gauge charge level
    bool boss_warning = false;      // threat / boss / critical alert
    bool boss_phase = false;        // true during boss encounter
    uint32_t score = 0;
    uint32_t hi_score = 100000;
    uint32_t score_delta_sec = 0;   // recent score/sec combat rate
    uint32_t stage = 1;             // 1..8
    uint32_t stage_phase = 0;
    uint32_t stage_frames = 0;
    float weapon_flare = 0.0f;      // 0..1 flash on Fighter<->Armor transformation or score surge
    float hit_flare = 0.0f;         // 0..1 red alert flash when losing a unit
    float score_hist[kHistLen] = {}; // 0..1 normalized recent score-rate sparkline (oldest..newest)
    uint16_t pad_bits = 0xFFFF;     // Saturn standard pad word (active low) for live M2 input gadget
};

class TelemetryReader {
public:
    static constexpr uint32_t kGameMode    = 0x0C929E;
    static constexpr uint32_t kPilotUnit   = 0x0C92AC;
    static constexpr uint32_t kCredits     = 0x0C92E8;
    static constexpr uint32_t kScore       = 0x0C9308;
    static constexpr uint32_t kHiScore     = 0x0C9310;
    static constexpr uint32_t kLives       = 0x0C9328;
    static constexpr uint32_t kBusterGauge = 0x0C932C;
    static constexpr uint32_t kGearForm    = 0x0C293E;
    static constexpr uint32_t kStage       = 0x0C9474;
    static constexpr uint32_t kStageFrames = 0x0C94B0;

    static uint16_t rd16(const uint8_t* p, uint32_t off) {
        return (uint16_t)((uint16_t)p[off] << 8 | p[off + 1]);
    }
    static uint32_t rd32(const uint8_t* p, uint32_t off) {
        return ((uint32_t)p[off] << 24) | ((uint32_t)p[off + 1] << 16) |
               ((uint32_t)p[off + 2] << 8) | p[off + 3];
    }

    void update(const uint8_t* wram_hi, GameTelemetry& t, uint16_t pad_word = 0xFFFF) {
        GameTelemetry n;
        n.pad_bits = pad_word;

        const uint16_t mode_raw   = rd16(wram_hi, kGameMode);
        const uint16_t pilot_raw  = rd16(wram_hi, kPilotUnit);
        const uint32_t cred_raw   = rd32(wram_hi, kCredits);
        const uint32_t score_raw  = rd32(wram_hi, kScore);
        const uint32_t hisc_raw   = rd32(wram_hi, kHiScore);
        const uint32_t lives_raw  = rd32(wram_hi, kLives);
        const uint32_t gauge_raw  = rd32(wram_hi, kBusterGauge);
        const uint16_t form_raw   = rd16(wram_hi, kGearForm);
        const uint32_t stage_raw  = rd32(wram_hi, kStage);
        const uint32_t sframes    = rd32(wram_hi, kStageFrames);

        // Active gameplay check: Hi-Score initialized (>= 10000), stage in 1..8, frame counter advancing, lives sane.
        const bool in_stage = (hisc_raw >= 10000 && hisc_raw <= 99999999u) &&
                              (lives_raw <= 15u) && (pilot_raw <= 2u) &&
                              (stage_raw >= 1u && stage_raw <= 8u) &&
                              (sframes > 0u && sframes < 1000000u);
        n.valid = in_stage;
        if (in_stage) {
            n.saturn_mode = (mode_raw != 0u);
            n.lives = (int)lives_raw;
            n.credits = (int)std::min(cred_raw, 9u);
            n.speed = (int)pilot_raw;                 // 0=Keith, 1=Lisa, 2=Lloyd
            n.weapon = (form_raw != 0u) ? 1 : 0;      // 0=Fighter, 1=Armor
            n.weapon_mask = 0x03u;
            n.stage = stage_raw;
            n.stage_frames = sframes;
            n.score = score_raw;
            n.hi_score = std::max(score_raw, hisc_raw);

            // Buster / Special Gauge: scales smoothly from 0..120 (max charge)
            const float g_norm = std::clamp((float)gauge_raw / 120.0f, 0.0f, 1.0f);
            n.overweapon_energy = g_norm;
            n.overweapon_active = (g_norm >= 0.85f);
            n.weapon_level = (g_norm >= 0.98f) ? 2 : ((g_norm >= 0.50f) ? 1 : 0);

            // Tracer Squad readiness indicators (1..3 based on Buster Gauge / active form)
            n.craw = (g_norm >= 0.85f) ? 3 : ((g_norm >= 0.35f) ? 2 : 1);

            uint32_t delta = 0;
            if (was_valid_) {
                if (n.weapon != prev_weapon_) weapon_flare_ = 1.0f;
                if (n.score > prev_score_) {
                    delta = n.score - prev_score_;
                    combat_energy_ = std::min(1.0f, combat_energy_ + (delta >= 500 ? 0.30f : 0.12f));
                    if (delta >= 2000) weapon_flare_ = 0.85f;
                }
                if (n.lives < prev_lives_) hit_flare_ = 1.0f;
            }

            bucket_score_ += delta;
            if (++bucket_frames_ >= 15) {
                const uint32_t per_sec = bucket_score_ * 4u;
                last_rate_sec_ = per_sec;
                const float norm = std::min(1.0f, (float)per_sec / 6000.0f);
                std::memmove(hist_, hist_ + 1, (GameTelemetry::kHistLen - 1) * sizeof(float));
                hist_[GameTelemetry::kHistLen - 1] = norm;
                bucket_score_ = 0;
                bucket_frames_ = 0;
            }
            n.score_delta_sec = last_rate_sec_;
            std::memcpy(n.score_hist, hist_, sizeof hist_);

            combat_energy_ *= 0.985f;
            weapon_flare_  *= 0.92f;
            hit_flare_     *= 0.95f;

            // Boss phase heuristically triggers deep in stage (> 60s) or on high combat surge / critical stock
            n.stage_phase = (sframes >= 3600u) ? 3u : ((sframes >= 1800u) ? 2u : 1u);
            n.boss_phase = (sframes >= 3600u);
            n.boss_warning = n.boss_phase || (n.lives == 0) || (hit_flare_ > 0.15f);
            n.weapon_flare = weapon_flare_;
            n.hit_flare = hit_flare_;

            prev_weapon_ = n.weapon;
            prev_score_ = n.score;
            prev_lives_ = n.lives;
        } else {
            combat_energy_ *= 0.95f;
            weapon_flare_  *= 0.90f;
            hit_flare_     *= 0.90f;
            std::memcpy(n.score_hist, hist_, sizeof hist_);
        }
        was_valid_ = in_stage;
        t = n;
    }

    void reset() {
        was_valid_ = false;
        combat_energy_ = 0.0f;
        weapon_flare_ = 0.0f;
        hit_flare_ = 0.0f;
        bucket_score_ = 0;
        bucket_frames_ = 0;
        last_rate_sec_ = 0;
        std::memset(hist_, 0, sizeof hist_);
    }

private:
    bool was_valid_ = false;
    int prev_weapon_ = 0, prev_lives_ = 2;
    uint32_t prev_score_ = 0;
    uint32_t bucket_score_ = 0, bucket_frames_ = 0, last_rate_sec_ = 0;
    float combat_energy_ = 0.0f, weapon_flare_ = 0.0f, hit_flare_ = 0.0f;
    float hist_[GameTelemetry::kHistLen] = {};
};
