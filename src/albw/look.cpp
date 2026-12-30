// Copyright 2026 aLinkBetweenScreens
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

#include "albw/look.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <memory>
#include <utility>
#include <imgui_internal.h>
#include "albw/game_font.h"
#include "dump.h"   // (native/runtime: the game file's release)

#ifdef __SWITCH__
extern "C" const void* albw_nx_font(size_t* size);   // the console's own font (native/runtime/nx.c)
#endif
extern "C" {   // look_fonts.c
extern const unsigned char albw_inter_regular[], albw_inter_regular_end[];
extern const unsigned char albw_inter_semibold[], albw_inter_semibold_end[];
extern const unsigned char albw_inter_bold[], albw_inter_bold_end[];
}

namespace ALBW::Look {
namespace {

constexpr float Pi = 3.14159265f;
struct Made { Face face; float size; ImFont* font; };
std::vector<Made> made;
ImVector<ImWchar> missing;     // what the game's font has not: Inter's
unsigned font_version = 0;   // the game's font in the atlas (GameFont::Version)

// The Japanese game's letters for the name box (a new file's Rename, which offers the name in kana), from the system's own
// Japanese font, added to the font just loaded. With that game only: they are a few thousand. Windows (Yu Gothic, MS
// Gothic), a Mac, SteamOS and Arch, Debian and Ubuntu, Fedora, Android.
void AddJapaneseLetters(ImFontAtlas* fonts, float size) {
    if (g_release != ALBW_JAPAN) return;
    for (const char* path : {"C:/Windows/Fonts/YuGothM.ttc", "C:/Windows/Fonts/msgothic.ttc", "/System/Library/Fonts/Supplemental/Arial Unicode.ttf",
                             "/usr/share/fonts/noto-cjk/NotoSansCJK-Regular.ttc", "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",
                             "/usr/share/fonts/google-noto-sans-cjk-fonts/NotoSansCJK-Regular.ttc", "/system/fonts/NotoSansCJK-Regular.ttc"}) {
        std::error_code error;
        if (!std::filesystem::exists(path, error)) continue;
        ImFontConfig config;
        config.MergeMode = true;
        config.OversampleH = config.OversampleV = 1;
        if (fonts->AddFontFromFileTTF(path, size, &config, fonts->GetGlyphRangesJapanese())) return;
    }
}

ImFont* Inter(ImFontAtlas* fonts, const unsigned char* from, const unsigned char* to, float size, const ImWchar* only = nullptr) {
    static constexpr ImWchar ranges[] = {0x20, 0x17F, 0x2010, 0x2026, 0};
    ImFontConfig config;
    config.FontDataOwnedByAtlas = false;
    config.OversampleH = size > 40.f ? 1 : 2;
    return fonts->AddFontFromMemoryTTF(const_cast<unsigned char*>(from), static_cast<int>(to - from), std::max(8.f, std::round(size)), &config, only ? only : ranges);
}

float Mitchell(float x) {
    x = std::fabs(x);
    if (x < 1.f) return (7.f * x * x * x - 12.f * x * x + 16.f / 3.f) / 6.f;
    if (x < 2.f) return (-7.f / 3.f * x * x * x + 12.f * x * x - 20.f * x + 32.f / 3.f) / 6.f;
    return 0.f;
}

// A letter's cell at `scale` times its size, `w` by `h` pixels: resampled smoothly, then its edge made as sharp as a pixel, so
// that the 3DS's small letters are clean on a 4K display. `out`: the atlas's, `pitch` a row.
void Enlarge(const GameFont::Font& font, const std::vector<float>& ink, float scale, int w, int h, unsigned char* out, int pitch) {
    const float reach = std::max(1.f, 1.f / scale);   // (smaller than the font: each pixel an average)
    const auto weights = [&](int to, int from, std::vector<std::array<float, 16>>& all, std::vector<int>& first) {
        all.assign(static_cast<std::size_t>(to), {});
        first.assign(static_cast<std::size_t>(to), 0);
        for (int i = 0; i < to; i++) {
            const float c = (static_cast<float>(i) + .5f) / scale - .5f;
            const int f = static_cast<int>(std::ceil(c - 2.f * reach));
            first[static_cast<std::size_t>(i)] = f;
            float sum = 0.f;
            auto& row = all[static_cast<std::size_t>(i)];
            for (int k = 0; k < 16; k++) sum += row[static_cast<std::size_t>(k)] = Mitchell((static_cast<float>(f + k) - c) / reach);
            for (float& v : row) v /= sum != 0.f ? sum : 1.f;
        }
        (void)from;
    };
    std::vector<std::array<float, 16>> wx, wy;
    std::vector<int> fx, fy;
    weights(w, font.width, wx, fx);
    weights(h, font.height, wy, fy);
    std::vector<float> rows(static_cast<std::size_t>(w) * static_cast<std::size_t>(font.height));
    for (int y = 0; y < font.height; y++)
        for (int x = 0; x < w; x++) {
            float v = 0.f;
            for (int k = 0; k < 16; k++)
                if (const int s = fx[static_cast<std::size_t>(x)] + k; s >= 0 && s < font.width)
                    v += ink[static_cast<std::size_t>(y * font.width + s)] * wx[static_cast<std::size_t>(x)][static_cast<std::size_t>(k)];
            rows[static_cast<std::size_t>(y * w + x)] = v;
        }
    const float slope = std::max(1.f, scale * 1.15f), middle = scale > 1.f ? .40f : .46f;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            float v = 0.f;
            for (int k = 0; k < 16; k++)
                if (const int s = fy[static_cast<std::size_t>(y)] + k; s >= 0 && s < font.height)
                    v += rows[static_cast<std::size_t>(s * w + x)] * wy[static_cast<std::size_t>(y)][static_cast<std::size_t>(k)];
            out[y * pitch + x] = static_cast<unsigned char>(std::clamp((v - middle) * slope + .5f, 0.f, 1.f) * 255.f + .5f);
        }
}

} // namespace

float shown = 1.f;

ImU32 C(unsigned rgb, float alpha) {
    return IM_COL32(rgb >> 16 & 255, rgb >> 8 & 255, rgb & 255, static_cast<int>(std::clamp(alpha * shown, 0.f, 1.f) * 255.f + .5f));
}

bool FontsOld() { return font_version != GameFont::Version(); }

void LoadFonts(float row, float start) {
    ImFontAtlas* const fonts = ImGui::GetIO().Fonts;
    fonts->Clear();
    made.clear();
    missing.clear();
    font_version = GameFont::Version();
    const auto own = GameFont::Get();
    struct Put { int rect; const GameFont::Glyph* glyph; float scale; int w, h; };
    std::vector<Put> put;
#ifdef __SWITCH__
    std::size_t console_bytes = 0;
    const void* const console = albw_nx_font(&console_bytes);   // the console's own, as in its menus
#endif
    if (own) {
        ImFontGlyphRangesBuilder has;
        for (ImWchar c = 0x20; c < 0x180; c++)
            if (std::none_of(own->glyphs.begin(), own->glyphs.end(), [&](const GameFont::Glyph& g) { return g.code == c; })) has.AddChar(c);
        for (const ImWchar c : {0x2010, 0x2013, 0x2014, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2026}) has.AddChar(static_cast<ImWchar>(c));
        has.BuildRanges(&missing);
    }
    const auto with_game = [&](float size, bool japanese) {
        const float px = std::max(8.f, std::round(size));
        ImFont* f = nullptr;
#ifdef __SWITCH__
        if (console) {
            ImFontConfig config;
            config.FontDataOwnedByAtlas = false;
            config.OversampleH = 1;
            f = fonts->AddFontFromMemoryTTF(const_cast<void*>(console), static_cast<int>(console_bytes), px, &config,
                                            own ? missing.Data : g_release == ALBW_JAPAN && japanese ? fonts->GetGlyphRangesJapanese() : nullptr);
        }
#endif
        if (!f) f = Inter(fonts, albw_inter_semibold, albw_inter_semibold_end, size, own ? missing.Data : nullptr);
        if (japanese) AddJapaneseLetters(fonts, px);
        made.push_back({Face::Game, px, f});
        if (!own) return f;
        const float scale = px * 1.14f / static_cast<float>(own->height);
        const float base = std::round(px * .80f) - static_cast<float>(own->baseline) * scale;   // (on Inter's baseline)
        const int w = static_cast<int>(std::ceil(static_cast<float>(own->width) * scale)), h = static_cast<int>(std::ceil(static_cast<float>(own->height) * scale));
        for (const auto& g : own->glyphs) {
            // (the spacing leaves room for the outlines, which are not drawn here)
            const int rect = fonts->AddCustomRectFontGlyph(f, static_cast<ImWchar>(g.code), w, h, (static_cast<float>(g.advance) - .7f) * scale,
                                                           {std::round((static_cast<float>(g.left) - .35f) * scale), std::round(base)});
            put.push_back({rect, &g, scale, w, h});
        }
        return f;
    };
    // (a size each for the rows' labels, their values and the notes: every letter as it was drawn; the Japanese game's few thousand
    // letters once)
    ImFont* field = nullptr;
    if (g_release == ALBW_JAPAN) {
        field = with_game(std::min(row, 48.f), true);
    } else {
        with_game(row * .84f, false);
        field = with_game(row * .92f, false);
        with_game(row, false);
    }
    with_game(std::min(row * 2.f, 110.f), false);
    if (start > 0.f) {
        const auto add = [&](Face face, float size) {
            const unsigned char* const from = face == Face::Bold ? albw_inter_bold : face == Face::SemiBold ? albw_inter_semibold : albw_inter_regular;
            const unsigned char* const to = face == Face::Bold ? albw_inter_bold_end : face == Face::SemiBold ? albw_inter_semibold_end : albw_inter_regular_end;
            made.push_back({face, std::max(8.f, std::round(size * start)), Inter(fonts, from, to, size * start)});
        };
        for (const float size : {13.f, 15.f}) add(Face::Regular, size);
        for (const float size : {13.5f, 15.f, 17.f}) add(Face::SemiBold, size);
        for (const float size : {17.f, 26.f, 30.f}) add(Face::Bold, size);
    }
    ImGui::GetIO().FontDefault = field;
    if (!fonts->Build()) return;
    unsigned char* pixels = nullptr;
    int width = 0, height = 0;
    fonts->GetTexDataAsAlpha8(&pixels, &width, &height);
    for (const Put& p : put)
        if (const ImFontAtlasCustomRect* const r = fonts->GetCustomRectByIndex(p.rect); r->IsPacked())
            Enlarge(*own, p.glyph->ink, p.scale, p.w, p.h, pixels + r->Y * width + r->X, width);
}

ImFont* FontFor(Face face, float px) {
    const Made* best = nullptr;   // the smallest at least as large, else the largest
    for (int any = 0; any < 2 && !best; any++)
        for (const Made& m : made) {
            if (m.face != face && !any) continue;
            const bool enough = m.size >= px - .75f, had = best && best->size >= px - .75f;
            if (!best || (enough ? !had || m.size < best->size : !had && m.size > best->size)) best = &m;
        }
    return best && best->font ? best->font : ImGui::GetFont();
}

ImVec2 Measure(Face face, float px, const std::string& text) {
    return FontFor(face, px)->CalcTextSizeA(px, FLT_MAX, 0.f, text.data(), text.data() + text.size());
}

void Text(ImDrawList* draw, Face face, float px, ImVec2 at, ImU32 color, const std::string& text) {
    if (!text.empty()) draw->AddText(FontFor(face, px), px, {std::floor(at.x), std::floor(at.y)}, color, text.data(), text.data() + text.size());
}

void TextCentered(ImDrawList* draw, Face face, float px, float x, float y, ImU32 color, const std::string& text) {
    Text(draw, face, px, {x - Measure(face, px, text).x * .5f, y}, color, text);
}

float FitSize(Face face, float px, const std::string& text, float width) {
    const float wide = Measure(face, px, text).x;
    return wide <= width ? px : px * std::clamp(width / wide * .995f, .6f, 1.f);
}

std::string Fit(Face face, float px, const std::string& text, float width) {
    if (Measure(face, px, text).x <= width) return text;
    std::string s = text;
    while (!s.empty()) {
        do s.pop_back(); while (!s.empty() && (static_cast<unsigned char>(s.back()) & 0xC0) == 0x80);
        if (!s.empty() && static_cast<unsigned char>(s.back()) >= 0xC0) s.pop_back();
        while (!s.empty() && s.back() == ' ') s.pop_back();
        if (Measure(face, px, s + "...").x <= width) return s + "...";
    }
    return s;
}

std::vector<std::string> Wrap(Face face, float px, const std::string& text, float width) {
    std::vector<std::string> lines;
    std::size_t at = 0;
    while (at <= text.size()) {
        const std::size_t end = std::min(text.find('\n', at), text.size());
        std::string line;
        for (std::size_t w = at; w < end;) {
            std::size_t next = std::min(text.find(' ', w), end);
            std::string word = text.substr(w, next - w);
            w = next + 1;
            const std::string longer = line.empty() ? word : line + " " + word;
            if (Measure(face, px, longer).x <= width) {
                line = longer;
                continue;
            }
            if (!line.empty()) lines.push_back(line);
            // (a word wider than the line, a path: broken where it must be)
            while (Measure(face, px, word).x > width && word.size() > 1) {
                std::size_t n = word.size();
                while (n > 1 && (Measure(face, px, word.substr(0, n)).x > width || (n < word.size() && (static_cast<unsigned char>(word[n]) & 0xC0) == 0x80))) --n;
                lines.push_back(word.substr(0, n));
                word.erase(0, n);
            }
            line = word;
        }
        lines.push_back(line);
        at = end + 1;
    }
    return lines;
}

void DrawIcon(ImDrawList* draw, Icon icon, ImVec2 c, float z, ImU32 color) {
    const float t = std::max(1.2f, z * .11f);
    switch (icon) {
    case Icon::Play: {
        const float h = z * .42f;
        draw->AddTriangleFilled({c.x - h * .75f, c.y - h}, {c.x + h, c.y}, {c.x - h * .75f, c.y + h}, color);
        break;
    }
    case Icon::Gear: {
        constexpr int teeth = 8;
        draw->PathClear();
        for (int i = 0; i < teeth * 4; i++) {   // (a tooth: two points out, two in)
            const float a = static_cast<float>(i) / (teeth * 4) * 2.f * Pi - Pi / teeth * .5f, r = z * (i % 4 == 1 || i % 4 == 2 ? .46f : .34f);
            draw->PathLineTo({c.x + std::cos(a) * r, c.y + std::sin(a) * r});
        }
        draw->PathStroke(color, ImDrawFlags_Closed, t);
        draw->AddCircle(c, z * .15f, color, 16, t);
        break;
    }
    case Icon::Close: {
        const float h = z * .3f;
        draw->AddLine({c.x - h, c.y - h}, {c.x + h, c.y + h}, color, t * 1.1f);
        draw->AddLine({c.x + h, c.y - h}, {c.x - h, c.y + h}, color, t * 1.1f);
        break;
    }
    case Icon::Folder: {
        const float w = z * .86f, h = z * .62f, x = c.x - w * .5f, y = c.y - h * .4f;
        const ImVec2 points[] = {{x, y + h}, {x, y - h * .18f}, {x + w * .36f, y - h * .18f}, {x + w * .46f, y}, {x + w, y}, {x + w, y + h}};
        draw->AddPolyline(points, 6, color, ImDrawFlags_Closed, t);
        break;
    }
    case Icon::Box: {   // (a game card)
        const float w = z * .78f, h = z * .7f;
        const ImVec2 a{c.x - w * .5f, c.y - h * .5f}, b{c.x + w * .5f, c.y + h * .5f};
        draw->AddRect(a, b, color, z * .08f, 0, t);
        draw->AddLine({a.x, a.y + h * .3f}, {b.x, a.y + h * .3f}, color, t);
        for (const float side : {-.12f, .12f}) draw->AddLine({c.x + w * side, a.y + h * .3f}, {c.x + w * side, a.y + h * .52f}, color, t);
        break;
    }
    case Icon::Check: {
        const float h = z * .34f;
        const ImVec2 points[] = {{c.x - h, c.y}, {c.x - h * .3f, c.y + h * .7f}, {c.x + h, c.y - h * .6f}};
        draw->AddPolyline(points, 3, color, 0, t * 1.2f);
        break;
    }
    case Icon::Star: {
        draw->PathClear();
        for (int i = 0; i < 10; i++) {
            const float a = Pi / 5.f * static_cast<float>(i) - Pi / 2.f, r = z * (i % 2 ? .21f : .46f);
            draw->PathLineTo({c.x + std::cos(a) * r, c.y + z * .03f + std::sin(a) * r});
        }
        draw->PathStroke(color, ImDrawFlags_Closed, t);
        break;
    }
    case Icon::Heart: {
        draw->PathClear();
        for (int i = 0; i < 40; i++) {
            const float a = static_cast<float>(i) / 40.f * 2.f * Pi, s = std::sin(a);
            const float x = 16.f * s * s * s, y = 13.f * std::cos(a) - 5.f * std::cos(2.f * a) - 2.f * std::cos(3.f * a) - std::cos(4.f * a);
            draw->PathLineTo({c.x + x * z * .026f, c.y - y * z * .026f});
        }
        draw->PathFillConcave(color);
        break;
    }
    case Icon::Download: {
        const float h = z * .36f;
        draw->AddLine({c.x, c.y - h}, {c.x, c.y + h * .4f}, color, t);
        const ImVec2 head[] = {{c.x - h * .6f, c.y - h * .2f}, {c.x, c.y + h * .4f}, {c.x + h * .6f, c.y - h * .2f}};
        draw->AddPolyline(head, 3, color, 0, t);
        draw->AddLine({c.x - h, c.y + h}, {c.x + h, c.y + h}, color, t);
        break;
    }
    case Icon::Discord: {
        // (its right half, from the middle of the top round to the middle of the mouth)
        static constexpr float half[][2] = {{0.f, -.29f}, {.13f, -.30f}, {.16f, -.36f}, {.33f, -.30f}, {.41f, -.15f}, {.46f, .06f}, {.47f, .23f},
                                            {.38f, .30f}, {.27f, .35f}, {.21f, .25f}, {.11f, .275f}, {0.f, .285f}};
        constexpr int n = static_cast<int>(std::size(half));
        draw->PathClear();
        for (int i = 0; i < n; i++) draw->PathLineTo({c.x + half[i][0] * z, c.y + half[i][1] * z});
        for (int i = n - 2; i > 0; i--) draw->PathLineTo({c.x - half[i][0] * z, c.y + half[i][1] * z});
        draw->PathStroke(color, ImDrawFlags_Closed, t);
        for (const float side : {-.165f, .165f}) draw->AddEllipseFilled({c.x + side * z, c.y + z * .02f}, {z * .08f, z * .095f}, color, 0.f, 16);
        break;
    }
    case Icon::Back: {
        const float h = z * .32f;
        draw->AddLine({c.x + h, c.y}, {c.x - h, c.y}, color, t);
        const ImVec2 head[] = {{c.x - h * .2f, c.y - h * .8f}, {c.x - h, c.y}, {c.x - h * .2f, c.y + h * .8f}};
        draw->AddPolyline(head, 3, color, 0, t);
        break;
    }
    case Icon::Flag: {
        const float h = z * .42f;
        draw->AddLine({c.x - h * .7f, c.y - h}, {c.x - h * .7f, c.y + h}, color, t);
        const ImVec2 cloth[] = {{c.x - h * .7f, c.y - h * .9f}, {c.x + h * .9f, c.y - h * .9f}, {c.x + h * .45f, c.y - h * .35f}, {c.x + h * .9f, c.y + h * .2f}, {c.x - h * .7f, c.y + h * .2f}};
        draw->AddPolyline(cloth, 5, color, 0, t);
        break;
    }
    case Icon::Chip: {
        const float h = z * .27f, o = z * .42f;
        draw->AddRect({c.x - h, c.y - h}, {c.x + h, c.y + h}, color, z * .06f, 0, t);
        for (const float p : {-.13f, .13f}) {
            const float q = p * z;
            draw->AddLine({c.x + q, c.y - o}, {c.x + q, c.y - h}, color, t);
            draw->AddLine({c.x + q, c.y + h}, {c.x + q, c.y + o}, color, t);
            draw->AddLine({c.x - o, c.y + q}, {c.x - h, c.y + q}, color, t);
            draw->AddLine({c.x + h, c.y + q}, {c.x + o, c.y + q}, color, t);
        }
        break;
    }
    case Icon::None: break;
    }
}

// (tools/dev/make_icon.py's: the icon of the program and its window)
void Triangle(ImDrawList* draw, ImVec2 at, float size) {
    const float h = size * .84f, w = h / .866f, top = at.y + (size - h) * .5f, x = at.x + size * .5f;
    const ImVec2 a{x, top}, b{x + w * .5f, top + h}, c{x - w * .5f, top + h}, m{x, top + h * 2.f / 3.f};
    const auto in = [&](ImVec2 p, float k) { return ImVec2{p.x + (m.x - p.x) * k, p.y + (m.y - p.y) * k}; };
    draw->AddTriangleFilled(a, b, c, C(0x3A230F));
    const float rim = .07f, bevel = .34f;
    const ImVec2 a1 = in(a, rim), b1 = in(b, rim), c1 = in(c, rim), a2 = in(a, bevel), b2 = in(b, bevel), c2 = in(c, bevel);
    const ImVec2 left[] = {a1, a2, c2, c1}, right[] = {a1, b1, b2, a2}, low[] = {c1, c2, b2, b1};
    draw->AddConvexPolyFilled(left, 4, C(0xFFE588));
    draw->AddConvexPolyFilled(right, 4, C(0xD69B2C));
    draw->AddConvexPolyFilled(low, 4, C(0xA2660F));
    const int from = draw->VtxBuffer.Size;
    draw->AddTriangleFilled(a2, b2, c2, C(0xFFFFFF));
    ImGui::ShadeVertsLinearColorGradientKeepAlpha(draw, from, draw->VtxBuffer.Size, a2, {a2.x, b2.y}, C(0xF5C860), C(0xD9992F));
}

void Glow(ImDrawList* draw, ImVec2 c, float radius, unsigned rgb, float alpha) {
    constexpr int around = 48, rings = 10;
    const ImVec2 uv = ImGui::GetFontTexUvWhitePixel();
    draw->PrimReserve(around * rings * 6, around * (rings + 1));
    const auto base = static_cast<ImDrawIdx>(draw->_VtxCurrentIdx);
    for (int r = 0; r <= rings; r++) {
        const float t = static_cast<float>(r) / rings, k = (1.f - t) * (1.f - t);
        for (int i = 0; i < around; i++) {
            const float a = static_cast<float>(i) / around * 2.f * Pi;
            draw->PrimWriteVtx({c.x + std::cos(a) * radius * t, c.y + std::sin(a) * radius * t}, uv, C(rgb, alpha * k));
        }
    }
    for (int r = 0; r < rings; r++)
        for (int i = 0; i < around; i++) {
            const int j = (i + 1) % around, p = r * around, q = p + around;
            for (const int v : {p + i, q + i, q + j, p + i, q + j, p + j}) draw->PrimWriteIdx(static_cast<ImDrawIdx>(base + v));
        }
}

void Plate(ImDrawList* draw, ImVec2 a, ImVec2 b, float round, float k, float alpha) {
    draw->AddRectFilled({a.x - 3.f * k, a.y - 3.f * k}, {b.x + 3.f * k, b.y + 3.f * k}, C(Menu::Ink, .85f * alpha), round + 3.f * k);
    draw->AddRectFilled({a.x - 1.5f * k, a.y - 1.5f * k}, {b.x + 1.5f * k, b.y + 1.5f * k}, C(Menu::White, alpha), round + 1.5f * k);
    const int from = draw->VtxBuffer.Size;
    draw->AddRectFilled(a, b, C(0xFFFFFF, alpha), round);
    ImGui::ShadeVertsLinearColorGradientKeepAlpha(draw, from, draw->VtxBuffer.Size, a, {a.x, b.y}, C(Menu::Yellow), C(Menu::YellowLow));
}

void Board(ImDrawList* draw, ImVec2 a, ImVec2 b, float k, bool head) {
    const float round = 9.f * k;
    draw->AddRectFilled(a, b, C(Menu::Card, .96f), round);
    if (head) draw->AddRectFilled(a, {b.x, a.y + 6.f * k}, C(Menu::Green), round, ImDrawFlags_RoundCornersTop);
    draw->AddRect(a, b, C(Menu::Line), round, 0, std::max(1.f, 1.3f * k));
}

float Cap(ImDrawList* draw, ImVec2 at, float height, const std::string& name, bool shows) {
    const float px = height * .78f;
    const ImVec2 z = Measure(Face::Game, px, name);
    const float w = std::max(height, z.x + height * .5f);
    if (!shows) return w;
    draw->AddRectFilled(at, {at.x + w, at.y + height}, C(Menu::Cream), height * .22f);
    Text(draw, Face::Game, px, {at.x + (w - z.x) * .5f, at.y + (height - z.y) * .5f}, C(Menu::Ink), name);
    return w;
}

void Arrow(ImDrawList* draw, ImVec2 c, float s, int dir, ImU32 color) {
    const float d = static_cast<float>(dir);
    draw->AddTriangleFilled({c.x + d * s, c.y}, {c.x - d * s * .6f, c.y - s}, {c.x - d * s * .6f, c.y + s}, color);
}

void GreenStrip(ImDrawList* draw, ImVec2 a, ImVec2 b, float k) {
    draw->AddRectFilled(a, b, C(Menu::Bar));
    draw->PushClipRect(a, b, true);
    const float step = 44.f * k, s = 8.5f * k, h = s * .866f, center = (a.x + b.x) * .5f;
    int line = 0;
    for (float y = a.y + 13.f * k; y < b.y + h; y += 22.f * k, line++) {
        const float offset = (line % 2 ? step * .5f : 0.f);
        for (float x = center + offset - std::ceil((center - a.x) / step + 1.f) * step; x < b.x + step; x += step) {   // a Triforce
            const ImU32 c = C(Menu::Mark, .55f);
            draw->AddTriangleFilled({x, y - 2.f * h}, {x + s * .5f, y - h}, {x - s * .5f, y - h}, c);
            draw->AddTriangleFilled({x - s * .5f, y - h}, {x, y}, {x - s, y}, c);
            draw->AddTriangleFilled({x + s * .5f, y - h}, {x + s, y}, {x, y}, c);
        }
    }
    draw->PopClipRect();
}

} // namespace ALBW::Look
