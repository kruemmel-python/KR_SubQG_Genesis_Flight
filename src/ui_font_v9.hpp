#pragma once
// ============================================================================
// SUBQG - GENESIS FLIGHT V9: Smooth Anti-Aliased UTF-8 Font Atlas (Win32 GDI)
// Zero external DLLs, zero internet, native German Umlauts (Ä Ö Ü ä ö ü ß)
// Renders crisp Segoe UI Semibold glyphs into a single 1024x512 GL RGBA texture.
// Falls back cleanly to legacy 5x7 bitmap font ONLY if texture init fails.
// ============================================================================

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <GL/gl.h>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <algorithm>

namespace ui_v9 {

struct GlyphInfo {
    float u0=0, v0=0, u1=0, v1=0;
    float w=0, h=0, advance=0;
};

struct SmoothFont {
    static constexpr int ATLAS_W = 1024;
    static constexpr int ATLAS_H = 512;
    static constexpr int RASTER_PX = 40; // native crisp raster height
    GLuint texId = 0;
    bool ready = false;
    std::unordered_map<uint32_t, GlyphInfo> glyphs;

    static std::vector<uint32_t> utf8_to_codepoints(const std::string& s) {
        std::vector<uint32_t> out;
        size_t i = 0, n = s.size();
        while (i < n) {
            uint8_t c = (uint8_t)s[i];
            if (c < 0x80) { out.push_back(c); ++i; }
            else if ((c & 0xE0) == 0xC0 && i + 1 < n) {
                out.push_back(((uint32_t)(c & 0x1F) << 6) | (uint32_t)(s[i+1] & 0x3F)); i += 2;
            } else if ((c & 0xF0) == 0xE0 && i + 2 < n) {
                out.push_back(((uint32_t)(c & 0x0F) << 12) | ((uint32_t)(s[i+1] & 0x3F) << 6) | (uint32_t)(s[i+2] & 0x3F)); i += 3;
            } else if ((c & 0xF8) == 0xF0 && i + 3 < n) {
                out.push_back(((uint32_t)(c & 0x07) << 18) | ((uint32_t)(s[i+1] & 0x3F) << 12) | ((uint32_t)(s[i+2] & 0x3F) << 6) | (uint32_t)(s[i+3] & 0x3F)); i += 4;
            } else { ++i; }
        }
        return out;
    }

    bool init(const wchar_t* faceName = L"Segoe UI") {
        ready = false; glyphs.clear();
        HDC hdc = CreateCompatibleDC(nullptr);
        if (!hdc) return false;

        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = ATLAS_W;
        bmi.bmiHeader.biHeight = -ATLAS_H; // top-down
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        HBITMAP hbmp = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!hbmp || !bits) { DeleteDC(hdc); return false; }
        HGDIOBJ oldBmp = SelectObject(hdc, hbmp);

        HFONT hfont = CreateFontW(
            -RASTER_PX, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, faceName
        );
        if (!hfont) {
            SelectObject(hdc, oldBmp); DeleteObject(hbmp); DeleteDC(hdc); return false;
        }
        HGDIOBJ oldFont = SelectObject(hdc, hfont);
        SetBkMode(hdc, OPAQUE);
        SetBkColor(hdc, RGB(0, 0, 0));
        SetTextColor(hdc, RGB(255, 255, 255));

        std::vector<uint32_t> cps;
        for (uint32_t c = 32; c <= 126; ++c) cps.push_back(c);
        const uint32_t extra[] = {
            0x00C4, 0x00D6, 0x00DC, 0x00E4, 0x00F6, 0x00FC, 0x00DF, // Ä Ö Ü ä ö ü ß
            0x00B0, 0x00B2, 0x00B3, 0x00D7, 0x00B7, 0x2013, 0x2014, // ° ² ³ × · – —
            0x2190, 0x2192, 0x2191, 0x2193, 0x2022, 0x2026          // ← → ↑ ↓ • …
        };
        for (uint32_t c : extra) cps.push_back(c);

        // Zero buffer
        std::vector<uint8_t> rgba((size_t)ATLAS_W * (size_t)ATLAS_H * 4, 0);
        memset(bits, 0, (size_t)ATLAS_W * (size_t)ATLAS_H * 4);

        int penX = 4, penY = 4, rowH = 0;
        for (uint32_t cp : cps) {
            wchar_t wc = (wchar_t)cp;
            SIZE sz{};
            GetTextExtentPoint32W(hdc, &wc, 1, &sz);
            int gw = std::max(6, (int)sz.cx + 2);
            int gh = std::max(RASTER_PX, (int)sz.cy);
            if (penX + gw + 4 >= ATLAS_W) { penX = 4; penY += rowH + 4; rowH = 0; }
            if (penY + gh + 4 >= ATLAS_H) break;
            RECT rc{penX, penY, penX + gw, penY + gh};
            ExtTextOutW(hdc, penX + 1, penY, ETO_CLIPPED | ETO_OPAQUE, &rc, &wc, 1, nullptr);

            GlyphInfo gi;
            gi.u0 = (float)(penX + 0.5f) / (float)ATLAS_W;
            gi.v0 = (float)(penY + 0.5f) / (float)ATLAS_H;
            gi.u1 = (float)(penX + gw - 0.5f) / (float)ATLAS_W;
            gi.v1 = (float)(penY + gh - 0.5f) / (float)ATLAS_H;
            gi.w = (float)gw;
            gi.h = (float)gh;
            gi.advance = (float)std::max(4, (int)sz.cx);
            glyphs[cp] = gi;

            penX += gw + 4;
            rowH = std::max(rowH, gh);
        }
        GdiFlush();

        const uint8_t* src = (const uint8_t*)bits;
        for (size_t i = 0; i < (size_t)ATLAS_W * (size_t)ATLAS_H; ++i) {
            uint8_t a = src[i * 4 + 2]; // red channel luminance from white-on-black GDI
            rgba[i * 4 + 0] = 255;
            rgba[i * 4 + 1] = 255;
            rgba[i * 4 + 2] = 255;
            rgba[i * 4 + 3] = a;
        }

        SelectObject(hdc, oldFont); DeleteObject(hfont);
        SelectObject(hdc, oldBmp);  DeleteObject(hbmp);
        DeleteDC(hdc);

        glGenTextures(1, &texId);
        glBindTexture(GL_TEXTURE_2D, texId);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, ATLAS_W, ATLAS_H, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
        glBindTexture(GL_TEXTURE_2D, 0);

        ready = (texId != 0 && glyphs.size() >= 90);
        return ready;
    }

    float measure_width(const std::string& text, float pxHeight) const {
        if (!ready) return (float)text.size() * pxHeight * 0.6f;
        float sc = pxHeight / (float)RASTER_PX;
        float w = 0.0f;
        for (uint32_t cp : utf8_to_codepoints(text)) {
            auto it = glyphs.find(cp);
            if (it == glyphs.end()) it = glyphs.find((uint32_t)'?');
            if (it != glyphs.end()) w += it->second.advance * sc;
        }
        return w;
    }

    void draw(float x, float y, float pxHeight, const std::string& text,
              float r, float g, float b, float a = 1.0f) const {
        if (!ready) return;
        float sc = pxHeight / (float)RASTER_PX;
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texId);
        glColor4f(r, g, b, a);
        glBegin(GL_QUADS);
        float cx = x;
        for (uint32_t cp : utf8_to_codepoints(text)) {
            auto it = glyphs.find(cp);
            if (it == glyphs.end()) it = glyphs.find((uint32_t)'?');
            if (it == glyphs.end()) continue;
            const auto& gi = it->second;
            float gw = gi.w * sc;
            float gh = gi.h * sc;
            glTexCoord2f(gi.u0, gi.v0); glVertex2f(cx,      y);
            glTexCoord2f(gi.u1, gi.v0); glVertex2f(cx + gw, y);
            glTexCoord2f(gi.u1, gi.v1); glVertex2f(cx + gw, y + gh);
            glTexCoord2f(gi.u0, gi.v1); glVertex2f(cx,      y + gh);
            cx += gi.advance * sc;
        }
        glEnd();
        glBindTexture(GL_TEXTURE_2D, 0);
        glDisable(GL_TEXTURE_2D);
    }
};

// Simple UI primitives for modern sci-fi panels & progress bars
static inline void draw_panel(float x, float y, float w, float h,
                              float bgR, float bgG, float bgB, float bgA,
                              float acR, float acG, float acB, float acA = 0.85f) {
    glColor4f(bgR, bgG, bgB, bgA);
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
    // Crisp 1px border + luminous top accent bar
    glColor4f(acR, acG, acB, acA * 0.45f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
    glColor4f(acR, acG, acB, acA);
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + 2.5f); glVertex2f(x, y + 2.5f);
    glEnd();
}

static inline void draw_bar(float x, float y, float w, float h, float frac,
                            float r, float g, float b, float a = 0.92f) {
    frac = std::max(0.0f, std::min(1.0f, frac));
    glColor4f(0.06f, 0.09f, 0.14f, 0.85f);
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
    if (frac > 0.001f) {
        glColor4f(r, g, b, a);
        glBegin(GL_QUADS);
        glVertex2f(x, y); glVertex2f(x + w * frac, y); glVertex2f(x + w * frac, y + h); glVertex2f(x, y + h);
        glEnd();
    }
}

static inline bool point_in_rect(float px, float py, float x, float y, float w, float h) {
    return px >= x && px <= x + w && py >= y && py <= y + h;
}

} // namespace ui_v9
