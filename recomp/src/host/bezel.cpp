#include "bezel.h"
#include "image.h"
#ifndef RG_SDL2
#include "rg_font8x8.h"
#endif
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static constexpr float kPi = 3.14159265358979323846f;

// ------------------------------------------------------------------------------ layout

static bool parse_floats(const char* v, float* out, int n) {
    for (int i = 0; i < n; i++) {
        char* end;
        out[i] = std::strtof(v, &end);
        if (end == v) return false;
        v = end;
        while (*v == ',' || *v == ' ') v++;
    }
    return true;
}

bool BezelLayout::load(const std::string& ini_path) {
    FILE* f = std::fopen(ini_path.c_str(), "r");
    if (!f) return false;
    char line[512];
    bool have_window = false;
    while (std::fgets(line, sizeof line, f)) {
        char* eq = std::strchr(line, '=');
        if (line[0] == '#' || !eq) continue;
        *eq = 0;
        char* v = eq + 1;
        v[std::strcspn(v, "\r\n")] = 0;
        const std::string k = line;
        float a[4];
        if (k == "image") image = v;
        else if (k == "window" && parse_floats(v, a, 4)) { window = {a[0], a[1], a[2] + 1, a[3] + 1}; have_window = true; }
        else if (k == "panel.stage" && parse_floats(v, a, 4)) panel_stage = {a[0], a[1], a[2], a[3]};
        else if (k == "panel.weapons" && parse_floats(v, a, 4)) panel_weapons = {a[0], a[1], a[2], a[3]};
        else if (k == "panel.speed" && parse_floats(v, a, 4)) panel_speed = {a[0], a[1], a[2], a[3]};
        else if (k == "panel.craw" && parse_floats(v, a, 4)) panel_craw = {a[0], a[1], a[2], a[3]};
        else if (k == "panel.stock" && parse_floats(v, a, 4)) panel_stock = {a[0], a[1], a[2], a[3]};
        else if (k == "panel.score" && parse_floats(v, a, 4)) panel_score = {a[0], a[1], a[2], a[3]};
        else if (k == "panel.overweapon" && parse_floats(v, a, 4)) panel_overweapon = {a[0], a[1], a[2], a[3]};
        else if (k == "panel.threat" && parse_floats(v, a, 4)) panel_threat = {a[0], a[1], a[2], a[3]};
        else if (k == "panel.input" && parse_floats(v, a, 4)) panel_input = {a[0], a[1], a[2], a[3]};
        else if (k == "panel.system" && parse_floats(v, a, 4)) panel_system = {a[0], a[1], a[2], a[3]};
    }
    std::fclose(f);
    return have_window && !image.empty();
}

// ---------------------------------------------------------------------------- renderer

BezelRenderer::~BezelRenderer() { release(); }

void BezelRenderer::release() {
    if (art_tex_) { SDL_DestroyTexture(art_tex_); art_tex_ = nullptr; }
    if (glow_tex_) { SDL_DestroyTexture(glow_tex_); glow_tex_ = nullptr; }
    if (font_tex_) { SDL_DestroyTexture(font_tex_); font_tex_ = nullptr; }
    owner_ = nullptr;
}

bool BezelRenderer::load(const std::vector<std::string>& dirs, const char* name) {
    for (const std::string& d : dirs) {
        const std::string base = d.empty() ? std::string() : d + "/";
        BezelLayout lay;
        if (!lay.load(base + name + ".ini")) continue;
        int w = 0, h = 0;
        uint8_t* px = fh_image_load((base + lay.image).c_str(), &w, &h);
        if (!px) {
            std::fprintf(stderr, "bezel: cannot decode %s%s\n", base.c_str(), lay.image.c_str());
            continue;
        }
        pixels_.assign(px, px + (size_t)w * h * 4);
        fh_image_free(px);
        lay.img_w = w;
        lay.img_h = h;
        lay_ = lay;
        release();
        return true;
    }
    return false;
}

bool BezelRenderer::is_active(int out_w, int out_h, const BezelConfig& cfg) const {
    if (!cfg.enabled || !loaded() || out_w <= 0 || out_h <= 0) return false;
    return (float)out_w / (float)out_h >= 1.48f;
}

void BezelRenderer::art_rect(int out_w, int out_h, float& s, float& ox, float& oy) const {
    s = std::min((float)out_w / (float)lay_.img_w, (float)out_h / (float)lay_.img_h);
    ox = ((float)out_w - (float)lay_.img_w * s) * 0.5f;
    oy = ((float)out_h - (float)lay_.img_h * s) * 0.5f;
}

SDL_FRect BezelRenderer::compute_game_rect(int out_w, int out_h, const BezelConfig& cfg) const {
    if (!is_active(out_w, out_h, cfg)) return SDL_FRect{0, 0, (float)out_w, (float)out_h};
    float s, ox, oy;
    art_rect(out_w, out_h, s, ox, oy);
    const float wx = ox + lay_.window.x0 * s, wy = oy + lay_.window.y0 * s;
    const float ww = (lay_.window.x1 - lay_.window.x0) * s, wh = (lay_.window.y1 - lay_.window.y0) * s;
    float gw = ww, gh = ww * 0.75f;
    if (gh > wh) { gh = wh; gw = wh * (4.0f / 3.0f); }
    return SDL_FRect{std::floor(wx + (ww - gw) * 0.5f), std::floor(wy + (wh - gh) * 0.5f), std::floor(gw), std::floor(gh)};
}

void BezelRenderer::ensure_textures(SDL_Renderer* ren) {
    if (owner_ == ren && art_tex_) return;
    release();
    owner_ = ren;
    art_tex_ = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, lay_.img_w, lay_.img_h);
    if (art_tex_) {
        SDL_UpdateTexture(art_tex_, nullptr, pixels_.data(), lay_.img_w * 4);
        SDL_SetTextureScaleMode(art_tex_, SDL_SCALEMODE_LINEAR);
    }
    const int n = 64;
    std::vector<uint8_t> glow((size_t)n * n * 4);
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            const float dx = ((float)x + 0.5f) / (n * 0.5f) - 1.0f;
            const float dy = ((float)y + 0.5f) / (n * 0.5f) - 1.0f;
            const float d = std::sqrt(dx * dx + dy * dy);
            const float g = std::max(0.0f, 1.0f - d);
            uint8_t* gp = &glow[((size_t)y * n + x) * 4];
            gp[0] = gp[1] = gp[2] = 255;
            gp[3] = (uint8_t)std::min(255.0f, g * g * 255.0f);
        }
    }
    glow_tex_ = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, n, n);
    if (glow_tex_) {
        SDL_UpdateTexture(glow_tex_, nullptr, glow.data(), n * 4);
        SDL_SetTextureBlendMode(glow_tex_, SDL_BLENDMODE_ADD);
        SDL_SetTextureScaleMode(glow_tex_, SDL_SCALEMODE_LINEAR);
    }
    // 16x6 padded glyph atlas (ASCII 32..127, each 8x8 inside a 10x10 cell with 1px transparent gutter)
    const int fw = 16 * 10, fh = 6 * 10;
    std::vector<uint8_t> atlas((size_t)fw * fh * 4, 0);
    for (int ch = 32; ch < 128; ch++) {
        const int idx = ch - 32;
        const int cx = (idx % 16) * 10 + 1;
        const int cy = (idx / 16) * 10 + 1;
        const unsigned char* gl = rg_font8x8 + (size_t)ch * 8;
        for (int row = 0; row < 8; row++) {
            const unsigned char bits = gl[row];
            for (int col = 0; col < 8; col++) {
                if (!(bits & (1u << col))) continue;
                uint8_t* p = &atlas[((size_t)(cy + row) * fw + (cx + col)) * 4];
                p[0] = p[1] = p[2] = p[3] = 255;
            }
        }
    }
    font_tex_ = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, fw, fh);
    if (font_tex_) {
        SDL_UpdateTexture(font_tex_, nullptr, atlas.data(), fw * 4);
        SDL_SetTextureBlendMode(font_tex_, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(font_tex_, SDL_SCALEMODE_LINEAR);
    }
}

void BezelRenderer::render_back(SDL_Renderer* ren, int out_w, int out_h, const BezelConfig& cfg) {
    if (!is_active(out_w, out_h, cfg)) return;
    ensure_textures(ren);
    if (!art_tex_) return;
    float s, ox, oy;
    art_rect(out_w, out_h, s, ox, oy);
    SDL_FRect d{ox, oy, (float)lay_.img_w * s, (float)lay_.img_h * s};
    SDL_RenderTexture(ren, art_tex_, nullptr, &d);
}

// ------------------------------------------------------------------ Cockpit HUD helpers

namespace {

struct DrawCtx {
    SDL_Renderer* ren;
    SDL_Texture* glow;
    SDL_Texture* font;
    float s, ox, oy;
    std::vector<SDL_FRect> glyphs;

    float sx(float x) const { return ox + x * s; }
    float sy(float y) const { return oy + y * s; }
    float sw(float w) const { return w * s; }

    void fill(float x, float y, float w, float h, uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) const {
        SDL_SetRenderDrawColor(ren, r, g, b, a);
        SDL_FRect rc{std::floor(sx(x)), std::floor(sy(y)), std::max(1.0f, std::floor(sw(w))), std::max(1.0f, std::floor(sw(h)))};
        SDL_RenderFillRect(ren, &rc);
    }

    void box(float x, float y, float w, float h, uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) const {
        const float t = std::max(1.0f, std::floor(s));
        const float px = std::floor(sx(x)), py = std::floor(sy(y));
        const float pw = std::max(2.0f, std::floor(sw(w))), ph = std::max(2.0f, std::floor(sw(h)));
        SDL_SetRenderDrawColor(ren, r, g, b, a);
        SDL_FRect rs[4] = {
            {px, py, pw, t},
            {px, py + ph - t, pw, t},
            {px, py, t, ph},
            {px + pw - t, py, t, ph},
        };
        for (int i = 0; i < 4; i++) SDL_RenderFillRect(ren, &rs[i]);
    }

    void brackets(float x, float y, float w, float h, float len, uint8_t r, uint8_t g, uint8_t b, uint8_t a = 220) const {
        fill(x, y, len, 2, r, g, b, a);
        fill(x, y, 2, len, r, g, b, a);
        fill(x + w - len, y, len, 2, r, g, b, a);
        fill(x + w - 2, y, 2, len, r, g, b, a);
        fill(x, y + h - 2, len, 2, r, g, b, a);
        fill(x, y + h - len, 2, len, r, g, b, a);
        fill(x + w - len, y + h - 2, len, 2, r, g, b, a);
        fill(x + w - 2, y + h - len, 2, len, r, g, b, a);
    }

    void soft_glow(float cx, float cy, float rad, uint8_t r, uint8_t g, uint8_t b, float alpha) const {
        if (!glow || alpha <= 0.01f || rad <= 0.0f) return;
        SDL_SetTextureColorMod(glow, r, g, b);
        SDL_SetTextureAlphaMod(glow, (uint8_t)std::min(255.0f, alpha * 255.0f));
        SDL_FRect d{sx(cx - rad), sy(cy - rad), sw(rad * 2.0f), sw(rad * 2.0f)};
        SDL_RenderTexture(ren, glow, nullptr, &d);
    }

    void emit_bitmap_pass(float start_x, float start_y, float pix, float adv, const char* str,
                          uint8_t r, uint8_t g, uint8_t b, uint8_t a, bool bold) {
        const float ipix = std::round(pix);
        const bool exact_int = (pix >= 0.95f && std::fabs(pix - ipix) < 0.08f);
        if (exact_int || !font) {
            const float step = exact_int ? ipix : pix;
            const float cadv = exact_int ? (8.0f * ipix) : adv;
            glyphs.clear();
            float gx = std::round(start_x);
            const float gy = std::round(start_y);
            for (const char* p = str; *p; p++, gx += cadv) {
                const unsigned char* gl = rg_font8x8 + (size_t)(unsigned char)*p * 8;
                for (int row = 0; row < 8; row++) {
                    const unsigned char bits = gl[row];
                    if (!bits) continue;
                    const float ry0 = exact_int ? (gy + (float)row * ipix) : std::floor(gy + (float)row * step);
                    const float ry1 = exact_int ? (ry0 + ipix) : std::floor(gy + (float)(row + 1) * step);
                    const float rh = std::max(1.0f, ry1 - ry0);
                    int col = 0;
                    while (col < 8) {
                        while (col < 8 && !(bits & (1u << col))) col++;
                        if (col >= 8) break;
                        const int c0 = col;
                        while (col < 8 && (bits & (1u << col))) col++;
                        const float rx0 = exact_int ? (gx + (float)c0 * ipix) : std::floor(gx + (float)c0 * step);
                        const float rx1 = exact_int ? (gx + (float)col * ipix) : std::floor(gx + (float)col * step);
                        glyphs.push_back({rx0, ry0, std::max(1.0f, rx1 - rx0), rh});
                    }
                }
            }
            if (!glyphs.empty()) {
                SDL_SetRenderDrawColor(ren, r, g, b, a);
#ifdef RG_SDL2
                SDL_RenderFillRectsF(ren, glyphs.data(), (int)glyphs.size());
#else
                SDL_RenderFillRects(ren, glyphs.data(), (int)glyphs.size());
#endif
            }
            return;
        }
        SDL_SetTextureColorMod(font, r, g, b);
        SDL_SetTextureAlphaMod(font, a);
        const float gw = 8.0f * pix;
        float gx = start_x;
        for (const char* p = str; *p; p++, gx += adv) {
            const int ch = (unsigned char)*p;
            if (ch < 32 || ch >= 128) continue;
            const int idx = ch - 32;
            SDL_FRect src{(float)((idx % 16) * 10 + 1), (float)((idx / 16) * 10 + 1), 8.0f, 8.0f};
            SDL_FRect dst{gx, start_y, gw, gw};
            SDL_RenderTexture(ren, font, &src, &dst);
        }
        (void)bold;
    }

    void text(float x, float y, float scale, const char* str, uint8_t r, uint8_t g, uint8_t b,
              uint8_t a = 255, bool shadow = true, bool bold = false) {
        if (!str || !*str) return;
        const float pix = scale * s;
        const float adv = 8.0f * pix;
        const float px = sx(x), py = sy(y);
        if (shadow) {
            const float sh = std::max(1.0f, std::round(s));
            emit_bitmap_pass(px + sh, py + sh, pix, adv, str, 0, 0, 0, (uint8_t)(a * 3 / 4), bold);
        }
        emit_bitmap_pass(px, py, pix, adv, str, r, g, b, a, bold);
    }

    void text_bold(float x, float y, float scale, const char* str, uint8_t r, uint8_t g, uint8_t b,
                   uint8_t a = 255, bool shadow = true) {
        text(x, y, scale, str, r, g, b, a, shadow, true);
    }

    void text_right(float rx, float y, float scale, const char* str, uint8_t r, uint8_t g, uint8_t b,
                    uint8_t a = 255, bool bold = false) {
        const float w = (float)std::strlen(str) * 8.0f * scale;
        text(rx - w, y, scale, str, r, g, b, a, true, bold);
    }

    void text_center(float cx, float y, float scale, const char* str, uint8_t r, uint8_t g, uint8_t b,
                     uint8_t a = 255, bool shadow = true, bool bold = false) {
        const float w = (float)std::strlen(str) * 8.0f * scale;
        text(cx - w * 0.5f, y, scale, str, r, g, b, a, shadow, bold);
    }

    // Miniature Buster Gear Fighter silhouette for Hangar Stock (24x20 px)
    void ship_icon(float cx, float cy, bool lit, uint8_t r, uint8_t g, uint8_t b) const {
        const uint8_t a = lit ? 245 : 70;
        const uint8_t wr = lit ? 226 : 56, wg = lit ? 236 : 62, wb = lit ? 248 : 74;
        fill(cx - 10, cy - 2, 21, 4, wr, wg, wb, a);
        fill(cx + 8,  cy - 1,  5, 2, r,  g,  b,  a);
        fill(cx - 8,  cy - 6, 10, 4, r,  g,  b,  lit ? 220 : 52);
        fill(cx - 11, cy - 9,  6, 3, wr, wg, wb, lit ? 200 : 48);
        fill(cx - 8,  cy + 2, 10, 4, r,  g,  b,  lit ? 220 : 52);
        fill(cx - 11, cy + 6,  6, 3, wr, wg, wb, lit ? 200 : 48);
        fill(cx + 1,  cy - 2,  5, 2, 245, 196, 54, lit ? 255 : 55);
        if (lit) {
            fill(cx - 14, cy - 1, 4, 2, 92, 224, 255, 235);
            soft_glow(cx - 13, cy, 7.0f, r, g, b, 0.50f);
        }
    }

    // Large vector blueprint: FIGHTER FORM (High-Speed Space Jet) centered at (cx, cy)
    void fighter_blueprint(float cx, float cy, uint8_t r, uint8_t g, uint8_t b, float anim_t, bool anim) const {
        const float jet_fl = anim ? (0.65f + 0.35f * std::sin(anim_t * 18.0f)) : 0.85f;
        // Twin plasma afterburners
        fill(cx - 56, cy - 12, 16 * jet_fl, 5, 110, 230, 255, 230);
        fill(cx - 56, cy +  7, 16 * jet_fl, 5, 110, 230, 255, 230);
        soft_glow(cx - 46, cy - 9, 16.0f, r, g, b, 0.55f * jet_fl);
        soft_glow(cx - 46, cy + 9, 16.0f, r, g, b, 0.55f * jet_fl);

        // Swept upper & lower delta wings
        fill(cx - 32, cy - 34, 18, 6, 180, 196, 214, 230);
        fill(cx - 26, cy - 28, 30, 8, r, g, b, 235);
        fill(cx - 20, cy - 20, 42, 9, r, g, b, 245);
        fill(cx - 32, cy + 28, 18, 6, 180, 196, 214, 230);
        fill(cx - 26, cy + 20, 30, 8, r, g, b, 235);
        fill(cx - 20, cy + 11, 42, 9, r, g, b, 245);

        // Wing gold trim stripes
        fill(cx - 24, cy - 26, 20, 3, 245, 184, 46, 245);
        fill(cx - 24, cy + 23, 20, 3, 245, 184, 46, 245);

        // Twin rear engine pods
        fill(cx - 42, cy - 15, 24, 10, 62, 72, 86, 250);
        fill(cx - 42, cy +  5, 24, 10, 62, 72, 86, 250);
        box(cx - 42, cy - 15, 24, 10, 148, 166, 188, 220);
        box(cx - 42, cy +  5, 24, 10, 148, 166, 188, 220);

        // Main fuselage & pointed nosecone
        fill(cx - 30, cy - 9, 64, 18, 210, 222, 236, 250);
        fill(cx + 34, cy - 6, 18, 12, r, g, b, 250);
        fill(cx + 52, cy - 3, 14,  6, 232, 242, 252, 250);
        // Nose vulcan cannon barrel
        fill(cx + 42, cy +  5, 22, 3, 245, 184, 46, 235);

        // Cockpit visor canopy
        fill(cx + 6, cy - 5, 22, 10, 22, 30, 42, 255);
        fill(cx + 9, cy - 3, 16,  5, 92, 236, 255, 245);
        soft_glow(cx + 17, cy, 18.0f, 82, 210, 255, 0.35f);
    }

    // Large vector blueprint: ARMOR FORM (Bipedal Buster Gear Mecha) centered at (cx, cy)
    void armor_blueprint(float cx, float cy, uint8_t r, uint8_t g, uint8_t b, float anim_t, bool anim) const {
        const float chg = anim ? (0.70f + 0.30f * std::sin(anim_t * 10.0f)) : 0.85f;
        // Back booster thruster pack
        fill(cx - 26, cy - 22, 12, 24, 56, 64, 78, 245);
        fill(cx - 32, cy - 18,  6,  8, 92, 224, 255, (uint8_t)(210 * chg));
        soft_glow(cx - 32, cy - 14, 12.0f, 82, 210, 255, 0.35f * chg);

        // Armored bipedal legs & knees
        fill(cx - 18, cy + 12, 12, 22, 58, 68, 84, 250);
        fill(cx +  2, cy + 12, 12, 22, 58, 68, 84, 250);
        fill(cx - 19, cy + 16, 14,  7, r, g, b, 245);
        fill(cx +  1, cy + 16, 14,  7, r, g, b, 245);
        // Heavy mecha boots
        fill(cx - 21, cy + 32, 16,  7, 210, 220, 232, 250);
        fill(cx +  1, cy + 32, 18,  7, 210, 220, 232, 250);
        fill(cx - 19, cy + 34,  6,  3, 245, 184, 46, 240);
        fill(cx +  9, cy + 34,  6,  3, 245, 184, 46, 240);

        // Waist & armored skirt plates
        fill(cx - 14, cy +  4, 24, 10, 182, 198, 214, 245);
        fill(cx - 16, cy +  6,  8, 12, 72, 188, 152, 235);
        fill(cx +  4, cy +  6,  8, 12, 72, 188, 152, 235);

        // Torso chest armor & glowing reactor core
        fill(cx - 16, cy - 18, 28, 22, r, g, b, 250);
        box(cx - 16, cy - 18, 28, 22, 226, 236, 248, 210);
        fill(cx -  7, cy - 12, 10,  8, 245, 184, 46, 250);
        soft_glow(cx - 2, cy - 8, 16.0f, 245, 184, 46, 0.45f * chg);

        // Broad armored shoulder pauldrons with gold vents
        fill(cx - 28, cy - 26, 16, 14, r, g, b, 250);
        fill(cx +  8, cy - 26, 16, 14, r, g, b, 250);
        fill(cx - 26, cy - 24, 12,  4, 245, 184, 46, 250);
        fill(cx + 10, cy - 24, 12,  4, 245, 184, 46, 250);

        // Mecha head & sensor visor
        fill(cx -  8, cy - 34, 14, 14, 214, 224, 236, 250);
        fill(cx -  5, cy - 30, 10,  4, 245, 184, 46, 255);
        fill(cx -  4, cy - 38,  4,  5, r, g, b, 240);

        // Heavy Buster Rifle held forward (iconic silhouette from banner.png!)
        fill(cx -  4, cy -  2, 54,  8, 36, 42, 52, 255);
        box(cx -  4, cy -  2, 54,  8, 148, 162, 180, 235);
        fill(cx + 14, cy +  0, 32,  3, 232, 240, 248, 245);
        fill(cx + 48, cy -  3,  8, 10, 245, 184, 46, 245);
        soft_glow(cx + 55, cy + 2, 16.0f, 255, 184, 52, 0.55f * chg);
    }
};

const char* stage_codename(uint32_t st) {
    static const char* const kNames[8] = {
        "SPACE FLEET",
        "ASTEROID BELT",
        "BATTLESHIP",
        "RUINED CITY",
        "DESERT BASE",
        "FORTRESS GATE",
        "CORE LABYRINTH",
        "FINAL CORE",
    };
    if (st >= 1 && st <= 8) return kNames[st - 1];
    return "TACTICAL OPS";
}

void fmt_score9(uint32_t v, char* out, size_t n) {
    v %= 1000000000u;
    std::snprintf(out, n, "%03u,%03u,%03u", v / 1000000u, (v / 1000u) % 1000u, v % 1000u);
}

void fmt_rate(uint32_t v, char* out, size_t n) {
    if (v >= 1000000u) std::snprintf(out, n, "%u,%03u,%03u/S", v / 1000000u, (v / 1000u) % 1000u, v % 1000u);
    else if (v >= 1000u) std::snprintf(out, n, "%u,%03u/S", v / 1000u, v % 1000u);
    else std::snprintf(out, n, "%u/S", v);
}

bool has_panel(const BezelRect& r) { return r.x1 > r.x0 && r.y1 > r.y0; }

}  // namespace

void BezelRenderer::render_front(SDL_Renderer* ren, int out_w, int out_h, const GameTelemetry& tel,
                                 const BezelConfig& cfg, float t) {
    if (!is_active(out_w, out_h, cfg)) return;
    if (!cfg.hud && !cfg.anim) return;
    ensure_textures(ren);

    float s, ox, oy;
    art_rect(out_w, out_h, s, ox, oy);

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    DrawCtx ctx{ren, glow_tex_, font_tex_, s, ox, oy, {}};
    ctx.glyphs.reserve(256);

    const bool live = cfg.hud && tel.valid;
    const float anim_t = cfg.anim ? t : 0.0f;
    const bool is_armor = live ? (tel.weapon != 0) : (std::fmod(anim_t, 6.0f) >= 3.0f);
    const bool alert_any = live && tel.boss_warning;

    // --------------------------------------------------------- Reactive Viewport Hydraulic Rails
    {
        const float pulse = cfg.anim ? (0.70f + 0.30f * std::sin(anim_t * (alert_any ? 12.0f : 3.2f))) : 0.85f;
        const uint8_t rr = alert_any ? 245 : (is_armor ? 245 : 68);
        const uint8_t rg = alert_any ?  64 : (is_armor ? 184 : 168);
        const uint8_t rb = alert_any ?  58 : (is_armor ?  46 : 255);
        const uint8_t ra = (uint8_t)(190 * pulse);
        // Left & right optical rail channels (matching gen_m2_bezel.py)
        ctx.fill(229, 58, 2, 964, rr, rg, rb, ra);
        ctx.fill(1689, 58, 2, 964, rr, rg, rb, ra);
        for (float cy : {200.0f, 540.0f, 880.0f}) {
            ctx.fill(225, cy - 4, 4, 8, rr, rg, rb, 245);
            ctx.fill(1691, cy - 4, 4, 8, rr, rg, rb, 245);
            ctx.soft_glow(227, cy, 12.0f, rr, rg, rb, 0.38f * pulse);
            ctx.soft_glow(1693, cy, 12.0f, rr, rg, rb, 0.38f * pulse);
        }
    }

    // --------------------------------------------------------- L1: SORTIE / MISSION
    if (has_panel(lay_.panel_stage)) {
        const BezelRect& p = lay_.panel_stage;
        const float x0 = p.x0 + 4, y0 = p.y0 + 3, w = (p.x1 - p.x0) - 8;
        const uint32_t stg = live ? std::clamp(tel.stage, 1u, 8u) : 1u;
        char buf[32];
        std::snprintf(buf, sizeof buf, "STG %02u", stg);
        ctx.text(x0, y0 + 1, 2.0f, buf, 244, 248, 255);

        // Mode & LIVE/IDLE lamps on top right
        if (live) {
            ctx.fill(p.x1 - 44, y0 + 2, 40, 15, 18, 66, 48, 235);
            ctx.box(p.x1 - 44, y0 + 2, 40, 15, 52, 224, 172, 235);
            ctx.text_center(p.x1 - 24, y0 + 5, 1.0f, "LIVE", 118, 255, 198, 255, false, true);
        } else {
            ctx.fill(p.x1 - 44, y0 + 2, 40, 15, 34, 38, 48, 200);
            ctx.box(p.x1 - 44, y0 + 2, 40, 15, 92, 102, 118, 200);
            ctx.text_center(p.x1 - 24, y0 + 5, 1.0f, "IDLE", 162, 172, 188, 255, false, true);
        }

        // Stage codename + Mission Clock
        ctx.text_bold(x0, y0 + 23, 1.0f, stage_codename(stg), 245, 184, 46);
        const uint32_t secs = live ? (tel.stage_frames / 60u) : (uint32_t)anim_t;
        std::snprintf(buf, sizeof buf, "%02u:%02u", (secs / 60u) % 100u, secs % 60u);
        ctx.text_right(p.x1 - 4, y0 + 23, 1.0f, buf, 200, 214, 230, 255, true);

        // 8-Stage Sortie Ladder (pips 1..8)
        const float lad_y = y0 + 40;
        const float gap = 3.0f;
        const float pw = (w - gap * 7.0f) / 8.0f;
        for (uint32_t i = 1; i <= 8; i++) {
            const float px = x0 + (float)(i - 1) * (pw + gap);
            const bool cur = (i == stg);
            const bool done = (i < stg);
            if (cur) {
                ctx.fill(px, lad_y, pw, 12, 245, 184, 46, 245);
                ctx.box(px, lad_y, pw, 12, 255, 240, 192, 240);
                std::snprintf(buf, sizeof buf, "%u", i);
                ctx.text_center(px + pw * 0.5f, lad_y + 2, 1.0f, buf, 12, 14, 18, 255, false, true);
            } else if (done) {
                ctx.fill(px, lad_y, pw, 12, 86, 68, 24, 225);
                ctx.box(px, lad_y, pw, 12, 168, 128, 38, 210);
            } else {
                ctx.fill(px, lad_y, pw, 12, 22, 26, 34, 220);
                ctx.box(px, lad_y, pw, 12, 46, 54, 68, 200);
            }
        }

        // Bottom row: Mode tag + Stage progress bar
        const float bar_y = y0 + 60;
        const char* mode_lbl = (live && tel.boss_phase) ? "BOSS" : ((!live || tel.saturn_mode) ? "SATURN" : "ARCADE");
        const bool is_boss_lbl = (live && tel.boss_phase);
        ctx.fill(x0, bar_y, 52, 14, is_boss_lbl ? 132 : 24, is_boss_lbl ? 22 : 34, is_boss_lbl ? 22 : 48, 235);
        ctx.box(x0, bar_y, 52, 14, is_boss_lbl ? 255 : 68, is_boss_lbl ? 84 : 168, is_boss_lbl ? 74 : 255, 225);
        ctx.text_center(x0 + 26, bar_y + 3, 1.0f, mode_lbl,
                        is_boss_lbl ? 255 : 196, is_boss_lbl ? 232 : 228, is_boss_lbl ? 216 : 255, 255, false, true);

        const float bx = x0 + 58, bw = w - 58;
        ctx.fill(bx, bar_y + 2, bw, 10, 14, 17, 24, 235);
        ctx.box(bx, bar_y + 2, bw, 10, 52, 62, 78, 220);
        const float prog = live ? std::min(1.0f, (float)tel.stage_frames / 4800.0f)
                                : (0.35f + 0.25f * std::sin(anim_t * 0.4f));
        const float fw = std::max(2.0f, (bw - 4) * prog);
        ctx.fill(bx + 2, bar_y + 4, fw, 6,
                 is_boss_lbl ? 238 : 68, is_boss_lbl ? 68 : 168, is_boss_lbl ? 62 : 255, 245);
    }

    // --------------------------------------------------------- L2: BUSTER GEAR TRANSFORMATION BAY
    if (has_panel(lay_.panel_weapons)) {
        const BezelRect& p = lay_.panel_weapons;
        const float x0 = p.x0 + 4, y0 = p.y0 + 4, w = (p.x1 - p.x0) - 8;
        const bool buster_ready = live ? tel.overweapon_active : true;
        const float fl = live ? tel.weapon_flare : 0.0f;
        const float pulse = cfg.anim ? (0.85f + 0.15f * std::sin(anim_t * 5.0f)) : 1.0f;

        // Pilot livery tint for mecha blueprint
        const int unit = live ? std::clamp(tel.speed, 0, 2) : 0;
        static const uint8_t kUnitRGB[3][3] = {
            { 68, 158, 255},   // BG-01G Keith  - Cobalt
            {238,  78,  74},   // BG-02G Lisa   - Crimson
            {245, 184,  46},   // BG-03M Lloyd  - Gold
        };
        const uint8_t fr = is_armor ? 245 : 68;
        const uint8_t fg = is_armor ? 184 : 168;
        const uint8_t fb = is_armor ?  46 : 255;

        // Top Mode Selector Tabs: [FTR FIGHTER] vs [ARM ARMOR]
        const float tab_w = (w - 6.0f) * 0.5f;
        for (int m = 0; m < 2; m++) {
            const bool active = (m == 0) ? !is_armor : is_armor;
            const float tx = x0 + (float)m * (tab_w + 6.0f);
            const uint8_t tr = (m == 0) ? 68 : 245;
            const uint8_t tg = (m == 0) ? 168 : 184;
            const uint8_t tb = (m == 0) ? 255 : 46;
            if (active) {
                ctx.fill(tx, y0, tab_w, 24, tr, tg, tb, 240);
                ctx.box(tx, y0, tab_w, 24, 244, 250, 255, 235);
                ctx.text_center(tx + tab_w * 0.5f, y0 + 8, 1.0f, m == 0 ? "FTR:JET" : "ARM:MECH", 10, 12, 16, 255, false, true);
            } else {
                ctx.fill(tx, y0, tab_w, 24, 18, 22, 30, 225);
                ctx.box(tx, y0, tab_w, 24, 48, 56, 70, 210);
                ctx.text_center(tx + tab_w * 0.5f, y0 + 8, 1.0f, m == 0 ? "FTR:JET" : "ARM:MECH", 108, 120, 138, 220, false, false);
            }
        }

        // Interactive Blueprint Schematic Window
        const float sy = y0 + 30, sh = 144;
        ctx.fill(x0, sy, w, sh,
                 (uint8_t)(10 + fl * 46), (uint8_t)(13 + fl * 40), (uint8_t)(18 + fl * 32), 245);
        // Subtle schematic grid
        for (float gx = x0 + 24; gx < x0 + w - 8; gx += 24)
            ctx.fill(gx, sy + 2, 1, sh - 4, 24, 30, 40, 150);
        for (float gy = sy + 24; gy < sy + sh - 8; gy += 24)
            ctx.fill(x0 + 2, gy, w - 4, 1, 24, 30, 40, 150);
        ctx.box(x0, sy, w, sh, fr, fg, fb, (uint8_t)(185 * pulse));
        ctx.brackets(x0 + 4, sy + 4, w - 8, sh - 8, 10, fr, fg, fb, 240);

        // Draw live Fighter Jet or Armor Mecha blueprint!
        const float mcx = x0 + w * 0.5f;
        const float mcy = sy + sh * 0.45f;
        if (is_armor) {
            ctx.armor_blueprint(mcx, mcy, kUnitRGB[unit][0], kUnitRGB[unit][1], kUnitRGB[unit][2], anim_t, cfg.anim);
        } else {
            ctx.fighter_blueprint(mcx, mcy, kUnitRGB[unit][0], kUnitRGB[unit][1], kUnitRGB[unit][2], anim_t, cfg.anim);
        }

        // Schematic top-left & bottom captions
        ctx.text(x0 + 10, sy + 8, 1.0f, is_armor ? "ARMOR FORM" : "FIGHTER FORM", fr, fg, fb);
        const char* fstat = (fl > 0.25f) ? "> TRANSFORM!" : (is_armor ? "> MECHA LOCK-ON" : "> HIGH-SPEED JET");
        ctx.text_center(mcx, sy + sh - 18, 1.0f, fstat, fl > 0.25f ? 255 : 226, fl > 0.25f ? 245 : 236, fl > 0.25f ? 196 : 246);

        // Bottom Dual Weapon Core Cards
        const float wy0 = sy + sh + 8;
        // Card 1: Main Cannon
        ctx.fill(x0, wy0, w, 44, 16, 21, 28, 235);
        ctx.box(x0, wy0, w, 44, 52, 224, 172, 210);
        ctx.fill(x0, wy0, 4, 44, 52, 224, 172, 255);
        ctx.text_bold(x0 + 10, wy0 + 7, 1.0f, "MAIN CANNON", 232, 242, 250);
        ctx.text_right(p.x1 - 8, wy0 + 7, 1.0f, "ONLINE", 52, 224, 172, 255, true);
        ctx.text(x0 + 10, wy0 + 23, 1.0f, is_armor ? "HEAVY BEAM" : "TWIN VULCAN", 142, 164, 186);
        for (int b = 0; b < 5; b++) {
            ctx.fill(p.x1 - 12 - (float)(5 - b) * 8, wy0 + 24, 5, 7, 52, 224, 172, 225);
        }

        // Card 2: Buster Wave Special
        const float wy1 = wy0 + 50;
        const uint8_t br = buster_ready ? 255 : 168;
        const uint8_t bg = buster_ready ? 148 : 112;
        const uint8_t bb = buster_ready ?  42 :  58;
        ctx.fill(x0, wy1, w, 44, buster_ready ? 44 : 16, buster_ready ? 28 : 20, buster_ready ? 12 : 26, 235);
        ctx.box(x0, wy1, w, 44, br, bg, bb, buster_ready ? (uint8_t)(235 * pulse) : 165);
        ctx.fill(x0, wy1, 4, 44, br, bg, bb, 255);
        ctx.text_bold(x0 + 10, wy1 + 7, 1.0f, "BUSTER WAVE", buster_ready ? 255 : 196, buster_ready ? 242 : 206, buster_ready ? 204 : 218);
        ctx.text_right(p.x1 - 8, wy1 + 7, 1.0f, buster_ready ? "READY!" : "CHARGE", br, bg, bb, 255, true);
        const float chg_bar = live ? std::clamp(tel.overweapon_energy, 0.0f, 1.0f) : 0.75f;
        ctx.fill(x0 + 10, wy1 + 25, w - 20, 8, 12, 15, 22, 230);
        ctx.fill(x0 + 12, wy1 + 27, std::max(2.0f, (w - 24) * chg_bar), 4, br, bg, bb, 240);
        if (buster_ready) ctx.soft_glow(x0 + w * 0.5f, wy1 + 22, 28.0f, 255, 162, 46, 0.25f * pulse);
    }

    // --------------------------------------------------------- L3: PILOT / UNIT SELECT
    if (has_panel(lay_.panel_speed)) {
        const BezelRect& p = lay_.panel_speed;
        const float x0 = p.x0 + 4, y0 = p.y0 + 3, w = (p.x1 - p.x0) - 8;
        const int unit = live ? std::clamp(tel.speed, 0, 2) : 0;
        static const char* const kPilot[3] = {"KEITH SPADER", "LISA ROWLAND", "DR.B LLOYD"};
        static const char* const kCode[3]  = {"BG01G", "BG02G", "BG03M"};
        static const char* const kShort[3] = {"KEITH", "LISA", "LLOYD"};
        static const char* const kNum[3]   = {"01", "02", "03"};
        static const uint8_t kUCol[3][3] = {
            { 68, 168, 255},   // Keith - Cobalt Blue
            {238,  78,  74},   // Lisa  - Crimson Red
            {245, 184,  46},   // Lloyd - Heavy Gold
        };
        ctx.text_bold(x0, y0 + 2, 1.0f, kPilot[unit], kUCol[unit][0], kUCol[unit][1], kUCol[unit][2]);
        ctx.text_right(p.x1 - 4, y0 + 2, 1.0f, kCode[unit], 224, 234, 246, 255, true);

        const float gap = 5.0f;
        const float seg_w = (w - gap * 2.0f) / 3.0f;
        const float seg_y = y0 + 19;
        const float seg_h = (p.y1 - p.y0) - 26;
        for (int i = 0; i < 3; i++) {
            const float bx = x0 + (float)i * (seg_w + gap);
            const bool sel = (i == unit);
            if (sel) {
                ctx.fill(bx, seg_y, seg_w, seg_h, kUCol[i][0], kUCol[i][1], kUCol[i][2], 235);
                ctx.fill(bx + 2, seg_y + 2, seg_w - 4, 3, 250, 252, 255, 220);
                ctx.box(bx, seg_y, seg_w, seg_h, 240, 248, 255, 235);
                ctx.text_center(bx + seg_w * 0.5f, seg_y + seg_h * 0.5f - 9.0f, 1.0f, kNum[i], 10, 12, 16, 255, false, true);
                ctx.text_center(bx + seg_w * 0.5f, seg_y + seg_h * 0.5f + 3.0f, 1.0f, kShort[i], 10, 12, 16, 255, false, true);
            } else {
                ctx.fill(bx, seg_y, seg_w, seg_h, 19, 23, 30, 225);
                ctx.box(bx, seg_y, seg_w, seg_h, 48, 56, 70, 205);
                ctx.fill(bx, seg_y, seg_w, 3, kUCol[i][0], kUCol[i][1], kUCol[i][2], 125);
                ctx.text_center(bx + seg_w * 0.5f, seg_y + seg_h * 0.5f - 9.0f, 1.0f, kNum[i], 106, 118, 136, 210, false, true);
                ctx.text_center(bx + seg_w * 0.5f, seg_y + seg_h * 0.5f + 3.0f, 1.0f, kShort[i], 86, 98, 114, 210, false, false);
            }
        }
    }

    // --------------------------------------------------------- L4: TRACER SQUAD FORMATION
    if (has_panel(lay_.panel_craw)) {
        const BezelRect& p = lay_.panel_craw;
        const float x0 = p.x0 + 4, y0 = p.y0 + 3, w = (p.x1 - p.x0) - 8;
        const int craw = live ? std::clamp(tel.craw, 0, 3) : 2;
        const bool ovw = live && tel.overweapon_active;
        char buf[24];
        std::snprintf(buf, sizeof buf, "%d/3", craw);
        ctx.text(x0, y0 + 5, 1.0f, "DRONE LINK", 156, 172, 192);
        ctx.text_right(p.x1 - 4, y0, 2.0f, buf, ovw ? 245 : 52, ovw ? 184 : 224, ovw ? 46 : 172);

        const float gap = 6.0f;
        const float cw = (w - gap * 2.0f) / 3.0f;
        const float cy = y0 + 24;
        const float ch = (p.y1 - p.y0) - 31;

        // Horizontal datalink bus rail behind the 3 drone bays
        ctx.fill(x0 + 16, cy + ch * 0.38f - 1, w - 32, 2, ovw ? 245 : 52, ovw ? 184 : 224, ovw ? 46 : 172, 130);

        static const char* const kTrLbl[3] = {"GNR", "FTR", "BST"};
        for (int i = 0; i < 3; i++) {
            const float bx = x0 + (float)i * (cw + gap);
            const bool on = i < craw;
            const uint8_t cr = ovw ? 245 : 52, cg = ovw ? 184 : 224, cb = ovw ? 46 : 172;
            ctx.fill(bx, cy, cw, ch, on ? (ovw ? 34 : 14) : 14, on ? (ovw ? 26 : 30) : 17, on ? (ovw ? 12 : 28) : 24, 235);
            ctx.box(bx, cy, cw, ch, on ? cr : 44, on ? cg : 52, on ? cb : 66, 225);

            // Stylized Tracer Drone node (winglet + core)
            const float mx = bx + cw * 0.5f, my = cy + ch * 0.38f;
            if (on) {
                const float pulse = cfg.anim ? (0.75f + 0.25f * std::sin(anim_t * 4.2f + (float)i * 1.4f)) : 1.0f;
                ctx.soft_glow(mx, my, 18.0f, cr, cg, cb, 0.55f * pulse);
                ctx.fill(mx - 12, my - 3, 24, 6, cr, cg, cb, 200);
                ctx.fill(mx - 7, my - 8, 14, 16, cr, cg, cb, 235);
                ctx.fill(mx - 3, my - 4, 6, 8, 244, 255, 250, 250);
            } else {
                ctx.fill(mx - 10, my - 2, 20, 4, 42, 50, 62, 180);
                ctx.box(mx - 7, my - 7, 14, 14, 52, 62, 76, 185);
            }
            ctx.text_center(bx + cw * 0.5f, cy + ch - 14, 1.0f, kTrLbl[i], on ? 236 : 86, on ? 248 : 96, on ? 246 : 112, 255, true, on);
        }
    }

    // --------------------------------------------------------- L5: HANGAR STOCK / INTEGRITY
    if (has_panel(lay_.panel_stock)) {
        const BezelRect& p = lay_.panel_stock;
        const float x0 = p.x0 + 4, y0 = p.y0 + 3, w = (p.x1 - p.x0) - 8;
        const int lives = live ? std::clamp(tel.lives, 0, 9) : 2;
        const int creds = live ? std::clamp(tel.credits, 0, 9) : 2;
        const bool crit = live && (lives == 0 || tel.hit_flare > 0.2f);
        const bool warn = live && (lives == 1);
        const uint8_t cr = crit ? 238 : (warn ? 245 : 78);
        const uint8_t cg = crit ?  68 : (warn ? 184 : 186);
        const uint8_t cb = crit ?  62 : (warn ?  46 : 255);

        char buf[32];
        ctx.text(x0, y0 + 5, 1.0f, "BUSTER RESERVE", 156, 172, 192);
        std::snprintf(buf, sizeof buf, "x%d", lives);
        ctx.text_right(p.x1 - 4, y0, 2.0f, buf, cr, cg, cb);

        // Recessed hangar bay with 5 vector Buster silhouettes
        const float row_y = y0 + 25;
        ctx.fill(x0, row_y, w, 44, 12, 15, 20, 235);
        ctx.box(x0, row_y, w, 44, 48, 56, 70, 215);
        const int slots = 5;
        const float step = w / (float)slots;
        for (int i = 0; i < slots; i++) {
            const float cx = x0 + step * ((float)i + 0.5f);
            if (i > 0) ctx.fill(x0 + step * (float)i, row_y + 4, 1, 36, 28, 34, 44, 180);
            ctx.ship_icon(cx, row_y + 22, i < lives, cr, cg, cb);
        }

        // Armor integrity bar
        const float sy = row_y + 54;
        const char* status = crit ? "CRITICAL!" : (warn ? "CAUTION" : "NOMINAL");
        ctx.text(x0, sy, 1.0f, "INTEGRITY", 148, 164, 184);
        const bool flash = crit && cfg.anim && (std::fmod(anim_t, 0.4f) < 0.2f);
        ctx.text_right(p.x1 - 4, sy, 1.0f, status, flash ? 255 : cr, flash ? 236 : cg, flash ? 220 : cb, 255, true);

        const int segs = 10;
        const float gap = 3.0f;
        const float sw = (w - gap * (segs - 1)) / (float)segs;
        const int lit_n = std::clamp(lives * 2, 1, segs);
        for (int i = 0; i < segs; i++) {
            const bool lit = (lives > 0) && (i < lit_n);
            ctx.fill(x0 + (float)i * (sw + gap), sy + 16, sw, 14,
                     lit ? cr : 22, lit ? cg : 26, lit ? cb : 34, lit ? 240 : 195);
        }

        std::snprintf(buf, sizeof buf, "CREDITS: %d", creds);
        ctx.text(x0, sy + 38, 1.0f, buf, 245, 184, 46);
        ctx.text_right(p.x1 - 4, sy + 38, 1.0f, (!live || tel.saturn_mode) ? "SAT" : "ARC", 148, 166, 186, 255, true);
    }

    // --------------------------------------------------------- R1: FLIGHT SCORE & SPARKLINE
    if (has_panel(lay_.panel_score)) {
        const BezelRect& p = lay_.panel_score;
        const float x0 = p.x0 + 4, y0 = p.y0 + 3, w = (p.x1 - p.x0) - 8;
        const uint32_t sc = live ? tel.score : 12480u;
        const uint32_t hi = live ? std::max(tel.hi_score, sc) : 100000u;
        char buf[32];

        ctx.text(x0, y0, 1.0f, "CURRENT SCORE", 156, 172, 192);
        fmt_score9(sc, buf, sizeof buf);
        ctx.text_right(p.x1 - 4, y0 + 15, 2.0f, buf, 255, 242, 206);

        ctx.text(x0, y0 + 42, 1.0f, "HI-SCORE", 142, 158, 178);
        fmt_score9(hi, buf, sizeof buf);
        ctx.text_right(p.x1 - 4, y0 + 42, 1.0f, buf, 245, 184, 46, 255, true);

        const uint32_t rate = live ? tel.score_delta_sec : 12400u;
        ctx.text(x0, y0 + 59, 1.0f, "SCORE RATE", 142, 158, 178);
        fmt_rate(rate, buf, sizeof buf);
        ctx.text_right(p.x1 - 4, y0 + 59, 1.0f, buf, 52, 224, 172, 255, true);

        // 32-bar Tactical Oscilloscope Sparkline
        const float gx = x0, gy = y0 + 76, gw = w, gh = (p.y1 - y0) - 82;
        ctx.fill(gx, gy, gw, gh, 9, 11, 16, 245);
        ctx.box(gx, gy, gw, gh, 50, 58, 72, 225);
        ctx.fill(gx + 2, gy + gh * 0.33f, gw - 4, 1, 26, 32, 42, 180);
        ctx.fill(gx + 2, gy + gh * 0.66f, gw - 4, 1, 26, 32, 42, 180);
        const int n = GameTelemetry::kHistLen;
        const float bw = (gw - 8.0f) / (float)n;
        for (int i = 0; i < n; i++) {
            float v = live ? tel.score_hist[i]
                           : std::max(0.08f, 0.45f + 0.35f * std::sin(anim_t * 1.8f + (float)i * 0.35f) * std::cos((float)i * 0.17f));
            v = std::clamp(v, 0.0f, 1.0f);
            const float bh = std::max(2.0f, (gh - 6.0f) * v);
            const bool hot = v >= 0.72f, mid = v >= 0.38f;
            ctx.fill(gx + 4.0f + (float)i * bw, gy + gh - 3.0f - bh, std::max(1.5f, bw - 1.5f), bh,
                     hot ? 238 : (mid ? 245 : 52), hot ? 76 : (mid ? 184 : 224), hot ? 62 : (mid ? 46 : 172), 240);
        }
    }

    // --------------------------------------------------------- R2: BUSTER CORE REACTOR
    if (has_panel(lay_.panel_overweapon)) {
        const BezelRect& p = lay_.panel_overweapon;
        const float x0 = p.x0 + 4, y0 = p.y0 + 3, w = (p.x1 - p.x0) - 8;
        const float eng = live ? std::clamp(tel.overweapon_energy, 0.0f, 1.0f)
                               : (0.65f + 0.25f * std::sin(anim_t * 1.5f));
        const bool active = live ? tel.overweapon_active : (eng >= 0.75f);
        const int pct = (int)std::round(eng * 100.0f);

        char buf[24];
        if (active) {
            const bool blink = cfg.anim && (std::fmod(anim_t, 0.35f) < 0.18f);
            ctx.fill(x0, y0, 106, 18, blink ? 245 : 196, blink ? 184 : 112, 36, 245);
            ctx.text_center(x0 + 53, y0 + 5, 1.0f, "MAX BUSTER!", 10, 12, 16, 255, false, true);
        } else {
            ctx.fill(x0, y0, 86, 18, 22, 28, 38, 230);
            ctx.box(x0, y0, 86, 18, 68, 108, 148, 215);
            ctx.text_center(x0 + 43, y0 + 5, 1.0f, eng > 0.35f ? "CHARGING" : "STANDBY", 162, 206, 242, 255, false, true);
        }
        std::snprintf(buf, sizeof buf, "%d%%", pct);
        ctx.text_right(p.x1 - 4, y0, 2.0f, buf, active ? 245 : 78, active ? 184 : 196, active ? 46 : 255);

        // 16-segment horizontal reactor bar
        const float by = y0 + 28, bh = 32;
        ctx.fill(x0, by, w, bh, 10, 12, 17, 245);
        ctx.box(x0, by, w, bh, active ? 245 : 52, active ? 162 : 62, active ? 42 : 78, 235);
        const int segs = 16;
        const float gap = 2.5f;
        const float sw = (w - 8.0f - gap * (segs - 1)) / (float)segs;
        const int lit_n = (int)std::round(eng * (float)segs);
        for (int i = 0; i < segs; i++) {
            const float sx = x0 + 4.0f + (float)i * (sw + gap);
            const bool lit = i < lit_n;
            const bool hi = i >= 12, mid = i >= 7;
            uint8_t r = hi ? 238 : (mid ? 245 : 68);
            uint8_t g = hi ?  74 : (mid ? 184 : 176);
            uint8_t b = hi ?  52 : (mid ?  46 : 255);
            if (!lit) { r = 22; g = 26; b = 34; }
            ctx.fill(sx, by + 4, sw, bh - 8, r, g, b, lit ? 245 : 190);
        }

        // Charge tier readout
        const int lv = live ? tel.weapon_level : 1;
        ctx.text(x0, by + 42, 1.0f, "CORE OUTPUT", 148, 164, 184);
        if (lv >= 2) ctx.text_right(p.x1 - 4, by + 42, 1.0f, "BUSTER MAX", 245, 184, 46, 255, true);
        else if (lv == 1) ctx.text_right(p.x1 - 4, by + 42, 1.0f, "TRACER RDY", 255, 162, 54, 255, true);
        else ctx.text_right(p.x1 - 4, by + 42, 1.0f, "BUILDING", 112, 198, 245, 255, true);

        // Secondary output rail
        ctx.fill(x0, by + 62, w, 12, 14, 17, 24, 230);
        ctx.box(x0, by + 62, w, 12, 46, 56, 70, 210);
        const float pulse_w = (w - 4) * (active ? 1.0f : eng);
        ctx.fill(x0 + 2, by + 64, std::max(2.0f, pulse_w), 8, active ? 255 : 68, active ? 142 : 176, active ? 42 : 255, 230);
    }

    // --------------------------------------------------------- R3: TACTICAL RADAR & BOSS KLAXON
    if (has_panel(lay_.panel_threat)) {
        const BezelRect& p = lay_.panel_threat;
        const float x0 = p.x0 + 4, y0 = p.y0 + 3, w = (p.x1 - p.x0) - 8;
        const bool alert = live && tel.boss_warning;
        const bool boss = live && tel.boss_phase;

        if (alert) {
            const bool strobe = !cfg.anim || (std::fmod(anim_t, 0.42f) < 0.24f);
            ctx.fill(x0, y0, w, 54, strobe ? 148 : 48, strobe ? 22 : 12, strobe ? 20 : 14, 245);
            ctx.box(x0, y0, w, 54, 255, strobe ? 92 : 48, 48, 250);
            const int nst = 14;
            const float stw = w / (float)nst;
            for (int i = 0; i < nst; i++) {
                const bool yellow = ((i + (cfg.anim ? (int)(anim_t * 10.0f) : 0)) & 1) == 0;
                ctx.fill(x0 + (float)i * stw, y0 + 1, stw, 6, yellow ? 245 : 20, yellow ? 184 : 18, yellow ? 36 : 20, 245);
                ctx.fill(x0 + (float)i * stw, y0 + 47, stw, 6, yellow ? 245 : 20, yellow ? 184 : 18, yellow ? 36 : 20, 245);
            }
            const char* msg = boss ? "BOSS ALERT" : "CRITICAL!";
            ctx.text_center(x0 + w * 0.5f, y0 + 19, 2.0f, msg, 255, strobe ? 244 : 180, strobe ? 208 : 120);
            ctx.soft_glow(x0 + w * 0.5f, y0 + 27, 56.0f, 255, 56, 42, strobe ? 0.36f : 0.12f);
        } else {
            // Left: Live Animated Tactical Radar Scope (66x66)
            const float rsz = 64.0f;
            const float rcx = x0 + rsz * 0.5f, rcy = y0 + rsz * 0.5f;
            ctx.fill(x0, y0, rsz, rsz, 10, 15, 18, 245);
            ctx.box(x0, y0, rsz, rsz, 52, 168, 134, 200);
            // Crosshair & inner range box
            ctx.fill(x0 + 4, rcy, rsz - 8, 1, 28, 72, 60, 200);
            ctx.fill(rcx, y0 + 4, 1, rsz - 8, 28, 72, 60, 200);
            ctx.box(rcx - 16, rcy - 16, 32, 32, 26, 68, 58, 180);
            // Rotating radar sweep vector (4 dots along sweep angle)
            const float ang = anim_t * 2.4f;
            for (int k = 1; k <= 5; k++) {
                const float rad = (float)k * 5.2f;
                const float bx = rcx + std::cos(ang) * rad;
                const float by = rcy + std::sin(ang) * rad;
                ctx.fill(bx - 1, by - 1, 3, 3, 52, 224, 172, (uint8_t)(80 + k * 34));
            }
            // Hostile contact blips when live
            if (live) {
                for (int b = 0; b < 3; b++) {
                    const float ba = (float)b * 2.1f + 0.6f;
                    const float br = 12.0f + (float)(b * 7);
                    const float bx = rcx + std::cos(ba) * br;
                    const float by = rcy + std::sin(ba) * br;
                    const float bp = 0.5f + 0.5f * std::sin(anim_t * 6.0f + (float)b * 1.8f);
                    ctx.fill(bx - 2, by - 2, 4, 4, 245, 92, 64, (uint8_t)(120 + 135 * bp));
                }
            }
            // Center player pip
            ctx.fill(rcx - 2, rcy - 2, 4, 4, 68, 186, 255, 250);

            // Right: Sector status readout beside radar
            const float rx = x0 + rsz + 8;
            ctx.text(rx, y0 + 4, 1.0f, "SECTOR OPS", 142, 160, 180);
            ctx.text_bold(rx, y0 + 20, 1.0f, live ? "HOSTILES" : "SCANNING", live ? 52 : 146, live ? 224 : 168, live ? 172 : 192);
            ctx.text_bold(rx, y0 + 34, 1.0f, live ? "DETECTED" : "STANDBY", live ? 245 : 108, live ? 184 : 124, live ? 46 : 144);
            ctx.text(rx, y0 + 52, 1.0f, live ? "LOCK: OK" : "LOCK: --", 118, 148, 174);
        }

        // Bottom Threat Index bar
        const float my = y0 + 72;
        const float threat = alert ? 1.0f : (live ? std::clamp(tel.overweapon_energy, 0.15f, 0.95f) : 0.25f);
        ctx.text(x0, my, 1.0f, "THREAT INDEX", 148, 164, 184);
        ctx.text_right(p.x1 - 4, my, 1.0f, alert ? "EXTREME" : (threat > 0.6f ? "HIGH" : "NORMAL"),
                       alert ? 238 : (threat > 0.6f ? 245 : 68),
                       alert ?  68 : (threat > 0.6f ? 184 : 186),
                       alert ?  62 : (threat > 0.6f ?  46 : 255), 255, true);
        const int segs = 12;
        const float gap = 3.0f;
        const float sw = (w - gap * (segs - 1)) / (float)segs;
        const int lit_n = (int)std::round(threat * (float)segs);
        for (int i = 0; i < segs; i++) {
            const bool lit = i < lit_n;
            const bool red = i >= 8, amb = i >= 4;
            ctx.fill(x0 + (float)i * (sw + gap), my + 14, sw, 16,
                     lit ? (red ? 238 : (amb ? 245 : 68)) : 22,
                     lit ? (red ?  68 : (amb ? 184 : 186)) : 26,
                     lit ? (red ?  62 : (amb ?  46 : 255)) : 34, lit ? 240 : 190);
        }
        ctx.text_bold(x0, my + 38, 1.0f, boss ? "ENGAGE CORE TARGET" : "RADAR LOCK: NOMINAL",
                      boss ? 245 : 108, boss ? 116 : 128, boss ? 96 : 150);
    }

    // --------------------------------------------------------- R4: CONTROL DECK (INPUT MONITOR)
    if (has_panel(lay_.panel_input)) {
        const BezelRect& p = lay_.panel_input;
        const float x0 = p.x0 + 4, y0 = p.y0 + 4, w = (p.x1 - p.x0) - 8;
        const uint16_t pressed = (uint16_t)~tel.pad_bits;
        const bool b_up    = (pressed & 0x1000u) != 0;
        const bool b_down  = (pressed & 0x2000u) != 0;
        const bool b_left  = (pressed & 0x4000u) != 0;
        const bool b_right = (pressed & 0x8000u) != 0;
        const bool b_start = (pressed & 0x0800u) != 0;
        const bool b_a     = (pressed & 0x0400u) != 0;
        const bool b_b     = (pressed & 0x0100u) != 0;
        const bool b_c     = (pressed & 0x0200u) != 0;
        const bool b_x     = (pressed & 0x0040u) != 0;
        const bool b_y     = (pressed & 0x0020u) != 0;
        const bool b_z     = (pressed & 0x0010u) != 0;
        const bool b_l     = (pressed & 0x0008u) != 0;
        const bool b_r     = (pressed & 0x0080u) != 0;

        auto draw_btn = [&](float bx, float by, float bw, float bh, const char* lbl, bool on,
                            uint8_t cr, uint8_t cg, uint8_t cb) {
            ctx.fill(bx, by, bw, bh, on ? cr : 22, on ? cg : 26, on ? cb : 34, on ? 250 : 230);
            ctx.box(bx, by, bw, bh, on ? 255 : 64, on ? 255 : 74, on ? 255 : 90, 235);
            if (on) ctx.soft_glow(bx + bw * 0.5f, by + bh * 0.5f, std::max(bw, bh) * 0.9f, cr, cg, cb, 0.55f);
            ctx.text_center(bx + bw * 0.5f, by + (bh - 8.0f) * 0.5f, 1.0f, lbl,
                            on ? 10 : 182, on ? 12 : 194, on ? 16 : 210, 255, !on, true);
        };

        // Top L / START / R triggers
        draw_btn(x0,            y0 + 2, 68, 20, "L",  b_l,     68, 176, 255);
        draw_btn(p.x1 - 4 - 68, y0 + 2, 68, 20, "R",  b_r,     68, 176, 255);
        draw_btn(x0 + 77,       y0 + 4, 36, 16, "ST", b_start, 245, 184, 46);

        // Left: Recessed 8-way Cockpit Flight Stick Gate
        const float scx = x0 + 42, scy = y0 + 102;
        ctx.fill(scx - 39, scy - 39, 78, 78, 11, 13, 18, 240);
        ctx.box(scx - 39, scy - 39, 78, 78, 56, 66, 80, 225);
        ctx.brackets(scx - 36, scy - 36, 72, 72, 8, 245, 184, 46, 150);
        ctx.fill(scx - 33, scy - 1, 66, 2, 32, 38, 48, 200);
        ctx.fill(scx - 1, scy - 33, 2, 66, 32, 38, 48, 200);
        // 4 directional thruster LEDs
        ctx.fill(scx - 6, scy - 33, 12, 9, b_up    ? 245 : 28, b_up    ? 184 : 34, b_up    ? 46 : 44, 240);
        ctx.fill(scx - 6, scy + 24, 12, 9, b_down  ? 245 : 28, b_down  ? 184 : 34, b_down  ? 46 : 44, 240);
        ctx.fill(scx - 33, scy - 6, 9, 12, b_left  ? 245 : 28, b_left  ? 184 : 34, b_left  ? 46 : 44, 240);
        ctx.fill(scx + 24, scy - 6, 9, 12, b_right ? 245 : 28, b_right ? 184 : 34, b_right ? 46 : 44, 240);

        float dx = (float)(b_right ? 1 : 0) - (float)(b_left ? 1 : 0);
        float dy = (float)(b_down ? 1 : 0) - (float)(b_up ? 1 : 0);
        const bool moved = (dx != 0.0f || dy != 0.0f);
        if (dx != 0.0f && dy != 0.0f) { dx *= 0.7071f; dy *= 0.7071f; }
        const float kx = scx + dx * 18.0f, ky = scy + dy * 18.0f;
        if (moved) {
            ctx.fill(std::min(scx, kx) - 2, std::min(scy, ky) - 2,
                     std::fabs(kx - scx) + 4, std::fabs(ky - scy) + 4, 152, 166, 184, 200);
        }
        ctx.fill(kx - 10, ky - 10, 20, 20, moved ? 238 : 68, moved ? 72 : 158, moved ? 64 : 240, 250);
        ctx.box(kx - 10, ky - 10, 20, 20, 240, 248, 255, 235);
        ctx.fill(kx - 4, ky - 5, 5, 4, 255, 248, 242, 210);
        if (moved) ctx.soft_glow(kx, ky, 20.0f, 238, 72, 64, 0.65f);

        // Right: Classic Angled Sega Saturn 6-Button Deck (X Y Z / A B C)
        const float bx0 = x0 + 92;
        const float bsz_top = 27.0f, bsz_bot = 29.0f, bgap = 5.0f;
        draw_btn(bx0 + 0 * (bsz_top + bgap), y0 + 62, bsz_top, 24, "X", b_x,  68, 176, 255);
        draw_btn(bx0 + 1 * (bsz_top + bgap), y0 + 58, bsz_top, 24, "Y", b_y, 245, 184,  46);
        draw_btn(bx0 + 2 * (bsz_top + bgap), y0 + 54, bsz_top, 24, "Z", b_z, 238,  86, 152);

        draw_btn(bx0 + 0 * (bsz_bot + bgap), y0 + 104, bsz_bot, 28, "A", b_a,  52, 224, 172);
        draw_btn(bx0 + 1 * (bsz_bot + bgap), y0 + 100, bsz_bot, 28, "B", b_b, 245, 184,  46);
        draw_btn(bx0 + 2 * (bsz_bot + bgap), y0 + 96,  bsz_bot, 28, "C", b_c,  68, 176, 255);

        // Legend strip along bottom
        ctx.fill(x0, y0 + 162, w, 34, 14, 17, 23, 235);
        ctx.box(x0, y0 + 162, w, 34, 46, 54, 68, 215);
        ctx.text(x0 + 6, y0 + 168, 1.0f, "A:SHOT  B:FORM  C:TRC", 224, 234, 246);
        ctx.text(x0 + 6, y0 + 182, 1.0f, "X/Y/Z:ALT   ST:START", 132, 148, 168);
    }

    // --------------------------------------------------------- R5: SYSTEM BUS
    if (has_panel(lay_.panel_system)) {
        const BezelRect& p = lay_.panel_system;
        const float x0 = p.x0 + 4, y0 = p.y0 + 3, w = (p.x1 - p.x0) - 8;
        char buf[32];

        ctx.text(x0, y0 + 4, 1.0f, "RAM FEED", 142, 158, 178);
        ctx.text_right(p.x1 - 4, y0 + 4, 1.0f, live ? "LOCKED" : "STANDBY", live ? 52 : 245, live ? 224 : 184, live ? 172 : 46, 255, true);

        ctx.text(x0, y0 + 23, 1.0f, "VIDEO", 142, 158, 178);
        ctx.text_right(p.x1 - 4, y0 + 23, 1.0f, "4:3 60HZ", 214, 224, 236, 255, true);

        ctx.text(x0, y0 + 42, 1.0f, "AUDIO", 142, 158, 178);
        ctx.text_right(p.x1 - 4, y0 + 42, 1.0f, "44.1K PI", 214, 224, 236, 255, true);

        ctx.text(x0, y0 + 61, 1.0f, "FRAME", 142, 158, 178);
        std::snprintf(buf, sizeof buf, "%07u", live ? (tel.stage_frames % 10000000u) : ((uint32_t)(anim_t * 60.0f) % 10000000u));
        ctx.text_right(p.x1 - 4, y0 + 61, 1.0f, buf, 245, 184, 46, 255, true);

        // Live system activity equalizer strip (cobalt & amber alternating harmonic)
        const float ey = y0 + 86, eh = (p.y1 - y0) - 92;
        ctx.fill(x0, ey, w, eh, 10, 12, 17, 240);
        ctx.box(x0, ey, w, eh, 46, 54, 68, 215);
        const int bars = 16;
        const float bw = (w - 8.0f) / (float)bars;
        for (int i = 0; i < bars; i++) {
            const float ph = anim_t * 3.8f + (float)i * 0.55f;
            const float amp = live ? (0.30f + 0.60f * std::fabs(std::sin(ph)) * (0.4f + 0.6f * tel.overweapon_energy))
                                   : (0.18f + 0.25f * std::fabs(std::sin(ph * 0.6f)));
            const float bh = std::max(2.0f, (eh - 6.0f) * amp);
            const bool gold = (i % 4 == 0) || (amp > 0.72f);
            ctx.fill(x0 + 4.0f + (float)i * bw, ey + eh - 3.0f - bh, std::max(2.0f, bw - 2.0f), bh,
                     gold ? 245 : 68, gold ? 184 : 168, gold ? 46 : 255, live ? 225 : 145);
        }
    }

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

void draw_scanlines(SDL_Renderer* ren, const SDL_FRect& r, int lines, int strength) {
    if (strength <= 0 || lines <= 0) return;
    const float lh = r.h / (float)lines;
    if (lh < 2.0f) return;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, strength == 1 ? 70 : 140);
    const float gap = std::max(1.0f, std::floor(lh * 0.4f));
    for (int i = 0; i < lines; i++) {
        SDL_FRect g{r.x, std::floor(r.y + (float)(i + 1) * lh - gap), r.w, gap};
        SDL_RenderFillRect(ren, &g);
    }
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}
