// Copyright 2026 aLinkBetweenScreens
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

// The launcher's start screen: Play in the middle, with ways to the game's files, the mods and a problem's report under it, and
// a newer version, Discord, the settings and Quit at the top. Beside it its pages: the game's files, a list of folders to choose
// one from (it works with a controller too, and on a handheld without file windows), and the newer version.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <utility>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif
#include <imgui.h>
#include "albw/button_glyphs.h"
#include "albw/look.h"
#include "albw/overlay.h"
#include "albw/rows.h"
#include "dump.h"   // (native/runtime: the game file's release)

namespace ALBW {
namespace {

namespace fs = std::filesystem;
namespace S_ = Look::Start;
using Look::C;
using Look::Face;
using Look::Icon;
using Kind = OverlayAction::Kind;
using Code = LauncherSnapshot::Code;
using Saves = LauncherSnapshot::Saves;
using Update = LauncherSnapshot::Update;

// what the keys can be on, on every page of it
enum Item { ItemPlay, ItemFiles, ItemMods, ItemReport, ItemSync, ItemUpdate, ItemDiscord, ItemCoffee, ItemSettings, ItemQuit, ItemBack,
            ItemGame, ItemCode, ItemAndroid, ItemSaves, ItemSavesNo, ItemSavesFolder, ItemStray, ItemAlbwNative, ItemFolder, ItemInstall, ItemNews, ItemWindow, ItemList };
int item = ItemPlay;
float S = 1.f;   // the scale
Rows::Keys* keys = nullptr;

std::string Utf8(const fs::path& p) {
    const auto u = p.u8string();
    return {reinterpret_cast<const char*>(u.data()), u.size()};
}
fs::path FromUtf8(const std::string& s) { return fs::path(std::u8string(reinterpret_cast<const char8_t*>(s.data()), s.size())); }
std::string Lower(std::string s) {
    for (char& c : s) if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32);
    return s;
}

bool Fingers() { return ButtonGlyphs::device.load() == ButtonGlyphs::TouchScreen; }
bool Hover(ImVec2 a, ImVec2 b) { return Rows::Over(a, b) && !Rows::Keyed() && (!Fingers() || ImGui::GetIO().MouseDown[0]); }
bool On(int id) { return Rows::Keyed() && item == id; }
float Line() { return std::max(1.f, S); }

// Whether it is pressed; hot: the mouse is over it, or the selection on it
bool Pressable(int id, ImVec2 a, ImVec2 b, bool enabled, bool& hot) {
    hot = enabled && (Hover(a, b) || On(id));
    if (!enabled) return false;
    if (Rows::Clicked() && Rows::Over(a, b)) {
        item = id;
        return true;
    }
    if (item == id && keys->accept) {
        keys->accept = false;
        return true;
    }
    return false;
}

enum class Look_ { Primary, Secondary, Ghost };

bool Button(ImDrawList* d, int id, const std::string& label, ImVec2 a, ImVec2 size, Look_ kind, Icon icon, float px, bool enabled = true) {
    const ImVec2 b{a.x + size.x, a.y + size.y};
    bool hot = false;
    const bool hit = Pressable(id, a, b, enabled, hot);
    const float round = std::min(10.f * S, size.y * .5f), dim = enabled ? 1.f : .45f;
    unsigned color = S_::Text;
    if (kind == Look_::Primary) {
        d->AddRectFilled(a, b, C(hot ? S_::AccentHigh : S_::Accent, dim), round);
        color = 0xFFFFFF;
    } else if (kind == Look_::Secondary) {
        d->AddRectFilled(a, b, C(hot ? S_::SurfaceHigh : S_::Surface, dim), round);
        d->AddRect(a, b, C(hot ? 0x545963 : S_::Border, dim), round, 0, Line());
    } else if (hot) {
        d->AddRectFilled(a, b, C(S_::SurfaceHigh), round);
    } else {
        color = S_::TextDim;
    }
    if (On(id)) d->AddRect({a.x - 3.f * S, a.y - 3.f * S}, {b.x + 3.f * S, b.y + 3.f * S}, C(S_::Gold), round + 3.f * S, 0, std::max(1.5f, 2.f * S));
    const float iw = icon == Icon::None ? 0.f : px * 1.05f, gap = icon == Icon::None ? 0.f : px * .5f;
    const std::string text = Look::Fit(Face::SemiBold, px, label, size.x - iw - gap - 12.f * S);
    const ImVec2 z = Look::Measure(Face::SemiBold, px, text);
    const float x = (a.x + b.x - z.x - iw - gap) * .5f, y = (a.y + b.y) * .5f;
    Look::DrawIcon(d, icon, {x + iw * .5f, y}, iw, C(color, dim));
    Look::Text(d, Face::SemiBold, px, {x + iw + gap, y - z.y * .5f}, C(color, dim), text);
    return hit;
}

// A round one with an icon; its name comes under it while the mouse or the selection is on it
bool Round(ImDrawList* d, int id, Icon icon, ImVec2 a, float size, const char* name, float right) {
    const ImVec2 b{a.x + size, a.y + size}, c{a.x + size * .5f, a.y + size * .5f};
    bool hot = false;
    const bool hit = Pressable(id, a, b, true, hot);
    d->AddCircleFilled(c, size * .5f, C(hot ? S_::SurfaceHigh : S_::Surface), 48);
    if (On(id)) d->AddCircle(c, size * .5f + 3.f * S, C(S_::Gold), 48, std::max(1.5f, 2.f * S));
    Look::DrawIcon(d, icon, c, size * .46f, C(hot ? S_::Text : S_::TextDim));
    if (hot) {
        const float px = 12.5f * S;
        const ImVec2 z = Look::Measure(Face::SemiBold, px, name);
        const float w = z.x + 16.f * S;
        const ImVec2 ta{std::min(c.x - w * .5f, right - 8.f * S - w), b.y + 8.f * S}, tb{ta.x + w, ta.y + z.y + 8.f * S};
        d->AddRectFilled(ta, tb, C(S_::SurfaceHigh), 6.f * S);
        d->AddRect(ta, tb, C(S_::Border), 6.f * S, 0, Line());
        Look::Text(d, Face::SemiBold, px, {ta.x + 8.f * S, ta.y + 4.f * S}, C(S_::Text), name);
    }
    return hit;
}

// How far something is (below 0: under way)
void Bar(ImDrawList* d, ImVec2 a, float w, float part) {
    const float h = 5.f * S;
    d->AddRectFilled(a, {a.x + w, a.y + h}, C(S_::SurfaceHigh), h * .5f);
    if (part >= 0.f) {
        if (part > 0.f) d->AddRectFilled(a, {a.x + std::max(h, w * std::min(part, 1.f)), a.y + h}, C(S_::Gold), h * .5f);
        return;
    }
    const float t = static_cast<float>(std::fmod(ImGui::GetTime() * .7, 1.0)) * 1.3f - .15f;
    d->AddRectFilled({a.x + w * std::clamp(t - .15f, 0.f, 1.f), a.y}, {a.x + w * std::clamp(t + .15f, 0.f, 1.f), a.y + h}, C(S_::Gold), h * .5f);
}

void Brand(ImDrawList* d) {
    const float x = 28.f * S, y = 21.f * S, z = 30.f * S, px = 17.f * S;
    Look::Triangle(d, {x, y}, z);
    Look::Text(d, Face::Bold, px, {x + z + 10.f * S, y + (z - px * 1.2f) * .5f}, C(S_::Text), "A Link Between Screens");
}

// lines of text in the middle; where the next would begin
float Centered(ImDrawList* d, Face face, float px, float x, float y, unsigned color, const std::string& text, float width) {
    for (const std::string& line : Look::Wrap(face, px, text, width)) {
        Look::TextCentered(d, face, px, x, y, C(color), line);
        y += px * 1.35f;
    }
    return y;
}

const char* ReleaseName() { return g_release == ALBW_EUROPE ? "Europe" : g_release == ALBW_JAPAN ? "Japan" : "USA"; }

// ---- choosing a file or a folder ----

// Folder by folder, so that it works with a controller and in a full screen: the game's file, or the folder with saves in it
struct Browser {
    struct Entry { std::string name; fs::path path; bool folder, good; };   // good: what is looked for
    bool saves = false;            // a folder with saves; else the game's file
    fs::path at;                   // (empty: the drives and other places to start from)
    std::vector<Entry> entries;    // the first one leads up, if there is one
    int chosen = 0;
    float scroll = 0.f, want = 0.f;
} browser;
fs::path saves_place;              // the folder saves were last looked for in

fs::path Home() {
#ifdef _WIN32
    const wchar_t* const home = _wgetenv(L"USERPROFILE");
#else
    const char* const home = std::getenv("HOME");
#endif
    return home ? fs::path(home) : fs::path();
}

// The folder's list, with the selection on what the last one was (going up) or at the top
void Enter(const fs::path& to, const fs::path& on = {}) {
    std::error_code e;
    std::vector<Browser::Entry> list;
    const auto add = [&](const fs::path& p, const std::string& name) {
        if (fs::is_directory(p, e)) list.push_back({name, p, true, false});
    };
    browser.at = to;
    browser.scroll = browser.want = 0.f;
    browser.chosen = 0;
    if (to.empty()) {
        if (!Home().empty()) add(Home(), Utf8(Home().filename()));
#ifdef _WIN32
        const DWORD drives = GetLogicalDrives();
        for (int i = 0; i < 26; i++)
            if (drives >> i & 1) {
                const std::string name = std::string(1, static_cast<char>('A' + i)) + ":";
                add(fs::path(name + "\\"), name);
            }
#else
        for (const char* place : {"/run/media", "/media", "/mnt", "/Volumes"})   // (memory cards and other disks)
            for (const auto& d : fs::directory_iterator(place, fs::directory_options::skip_permission_denied, e)) {
                if (d.path().filename() != Home().filename()) add(d.path(), Utf8(d.path().filename()));
                else   // (.../the account's name/the disk)
                    for (const auto& p : fs::directory_iterator(d.path(), fs::directory_options::skip_permission_denied, e)) add(p.path(), Utf8(p.path().filename()));
            }
        add("/", "/");
#endif
        browser.entries = std::move(list);
        return;
    }
    for (fs::directory_iterator it(to, fs::directory_options::skip_permission_denied, e), end; !e && it != end; it.increment(e)) {
        const fs::path p = it->path();
        const std::string name = Utf8(p.filename());
        if (name.empty() || name[0] == '.' || name[0] == '$') continue;
#ifdef _WIN32
        if (const DWORD kind = GetFileAttributesW(p.c_str()); kind != INVALID_FILE_ATTRIBUTES && kind & FILE_ATTRIBUTE_HIDDEN) continue;
#endif
        std::error_code none;
        if (it->is_directory(none)) {
            list.push_back({name, p, true, false});
        } else if (!browser.saves) {
            const std::string kind = Lower(Utf8(p.extension()));
            if (kind == ".3ds" || kind == ".cci" || kind == ".cxi" || kind == ".zcci" || kind == ".zcxi") list.push_back({name, p, false, true});
        }
    }
    std::sort(list.begin(), list.end(), [](const Browser::Entry& a, const Browser::Entry& b) { return a.folder != b.folder ? !a.folder : Lower(a.name) < Lower(b.name); });
    if (browser.saves) list.insert(list.begin(), {"Look for saves in this folder", to, false, true});
    list.insert(list.begin(), {"..", to == to.root_path() ? fs::path() : to.parent_path(), true, false});
    browser.entries = std::move(list);
    for (std::size_t i = 1; i < browser.entries.size(); i++)
        if (browser.entries[i].path == on) browser.chosen = static_cast<int>(i);
    if (on.empty() && browser.entries.size() > 1) browser.chosen = 1;
}

} // namespace

void Overlay::Browse(const LauncherSnapshot& l, bool saves) {
#if defined(__ANDROID__) || defined(__SWITCH__)   // (the system's picker, or none)
    (void)l;
    Act(saves ? Kind::LauncherImportSaves : Kind::LauncherBrowse);
    return;
#endif
    if (std::getenv("PWR_TEST_BROWSE")) return Act(saves ? Kind::LauncherImportSaves : Kind::LauncherBrowse);   // (a test's choice)
    browser.saves = saves;
    browse_from = screen;
    screen = Screen::Browse;
    item = ItemList;
    std::error_code e;
    fs::path on = saves ? saves_place : FromUtf8(l.game);
    if (saves) Enter(!on.empty() && fs::is_directory(on, e) ? on : Home());
    else if (!on.empty() && fs::exists(on, e)) Enter(on.parent_path(), on);
    else Enter(Home());
}

void Overlay::DrawBrowser(const LauncherSnapshot& l) {
    ImDrawList* const d = ImGui::GetWindowDrawList();
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    Rows::Keys& k = *keys;
    Brand(d);
    const auto leave = [&] {
        screen = browse_from;
        item = browse_from == Screen::Start ? ItemPlay : browser.saves ? ItemSaves : ItemGame;
    };
    const float bz = 36.f * S;
    if (Round(d, ItemBack, Icon::Back, {size.x - 28.f * S - bz, 18.f * S}, bz, "Back", size.x) || k.back) return leave();
    const float w = std::min(size.x - 112.f * S, 820.f * S), x = (size.x - w) * .5f, top = 164.f * S, row = 44.f * S;
    Look::Text(d, Face::Bold, 26.f * S, {x, 84.f * S}, C(S_::Text), browser.saves ? "The folder with your saves" : "A Link Between Worlds");
    Look::Text(d, Face::Regular, 13.f * S, {x, 124.f * S}, C(S_::TextDim),
               Look::Fit(Face::Regular, 13.f * S, !browser.at.empty() ? Utf8(browser.at) : browser.saves ? "A 3DS backup (Checkpoint, JKSM), or an emulator's folder" : "A decrypted .3ds, .cci, .cxi or .zcci file", w));
    // the system's own window for it, where there is one
    if (l.can_browse) {
        const float ww = 210.f * S;
        if (Button(d, ItemWindow, "Use the system's window", {x + w - ww, 88.f * S}, {ww, 32.f * S}, Look_::Ghost, Icon::Folder, 13.f * S)) {
            Act(browser.saves ? Kind::LauncherImportSaves : Kind::LauncherBrowse);
            return leave();
        }
    }
    const int count = static_cast<int>(browser.entries.size()), fit = std::max(1, static_cast<int>((size.y - 40.f * S - top) / row));
    int& chosen = browser.chosen;
    if (item != ItemList) {   // up at the buttons
        if (k.down) item = ItemList;
        else if (k.right && item == ItemWindow) item = ItemBack;
        else if (k.left && item == ItemBack && l.can_browse) item = ItemWindow;
        k.left = k.right = k.up = k.down = k.accept = false;
    } else if (k.up && chosen == 0) {
        item = l.can_browse ? ItemWindow : ItemBack;
        k = {};
    }
    if (k.up) --chosen;
    if (k.down) chosen = std::min(count - 1, chosen + 1);
    if (k.previous) chosen -= fit;
    if (k.next) chosen = std::min(count - 1, chosen + fit);
    chosen = std::max(0, chosen);
    const float most = static_cast<float>(std::max(0, count - fit));
    const ImGuiIO& io = ImGui::GetIO();
    if (io.MouseWheel != 0.f) browser.want -= io.MouseWheel * 3.f;
    else if (Fingers() && io.MouseDown[0]) browser.want -= io.MouseDelta.y / row;
    else if (Rows::Keyed()) browser.want = std::clamp(browser.want, static_cast<float>(std::max(0, chosen - fit + 1)), static_cast<float>(chosen));
    browser.want = std::clamp(browser.want, 0.f, most);
    browser.scroll += (browser.want - browser.scroll) * (std::fabs(browser.want - browser.scroll) > static_cast<float>(fit) ? 1.f : Rows::Ease());
    if (std::fabs(browser.want - browser.scroll) < .01f) browser.scroll = browser.want;

    const ImVec2 a{x, top}, b{x + w, top + static_cast<float>(fit) * row};
    d->AddRectFilled(a, b, C(S_::Surface), 10.f * S);
    d->AddRect(a, b, C(S_::Border), 10.f * S, 0, Line());
    d->PushClipRect({a.x - 8.f * S, a.y}, {b.x + 8.f * S, b.y}, true);
    int picked = k.accept ? chosen : k.left && !browser.at.empty() ? 0 : -1;
    for (int i = std::max(0, static_cast<int>(browser.scroll) - 1); i < std::min(count, static_cast<int>(browser.scroll) + fit + 2); i++) {
        const Browser::Entry& n = browser.entries[static_cast<std::size_t>(i)];
        const ImVec2 p{x + 6.f * S, top + (static_cast<float>(i) - browser.scroll) * row + 3.f * S}, q{x + w - 6.f * S, p.y + row - 6.f * S};
        const bool there = Rows::Keyed() && item == ItemList && i == chosen, over = Hover(p, q) && Rows::Over(a, b), on = over || there;
        if (Rows::Clicked() && Rows::Over(p, q) && Rows::Over(a, b)) picked = chosen = i;
        if (on) d->AddRectFilled(p, q, C(S_::SurfaceHigh), 7.f * S);
        if (there) d->AddRect(p, q, C(S_::Gold), 7.f * S, 0, std::max(1.5f, 2.f * S));
        const float iz = 20.f * S, cy = (p.y + q.y) * .5f, px = 15.f * S;
        const Face face = n.good ? Face::SemiBold : Face::Regular;
        Look::DrawIcon(d, i == 0 && n.name == ".." ? Icon::Back : n.folder ? Icon::Folder : n.good && browser.saves ? Icon::Check : Icon::Box, {p.x + 14.f * S + iz * .5f, cy}, iz, C(n.good ? S_::Gold : S_::TextDim));
        Look::Text(d, face, px, {p.x + 28.f * S + iz, cy - px * .6f}, C(on || n.good ? S_::Text : S_::TextDim), Look::Fit(face, px, n.name, w - 90.f * S - iz));
    }
    d->PopClipRect();
    if (most > 0.f) {
        const float h = b.y - a.y - 16.f * S, t = std::max(24.f * S, h * static_cast<float>(fit) / static_cast<float>(count)), y = a.y + 8.f * S + (h - t) * (browser.scroll / most);
        d->AddRectFilled({b.x + 7.f * S, y}, {b.x + 11.f * S, y + t}, C(S_::Border), 2.f * S);
    }
    if (picked < 0 || picked >= count) return;
    const Browser::Entry n = browser.entries[static_cast<std::size_t>(picked)];
    if (n.good) {
        if (browser.saves) saves_place = n.path;
        Act(browser.saves ? Kind::LauncherImportSaves : Kind::LauncherGame, 0, Utf8(n.path));
        leave();
        if (browser.saves) screen = Screen::Files, item = ItemSaves;
    } else {
        Enter(n.path, picked == 0 && n.name == ".." ? browser.at : fs::path());
    }
}

// The game's file, its code, the saves and the user folder, a card each
void Overlay::DrawFiles(const LauncherSnapshot& l) {
    ImDrawList* const d = ImGui::GetWindowDrawList();
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    Rows::Keys& k = *keys;
    Brand(d);
    // the keys: from card to card, and between a card's two buttons (as they were in the last frame)
    static std::vector<std::vector<int>> stops;
    {
        int at = -1, side = 0;
        for (std::size_t i = 0; i < stops.size(); i++)
            for (std::size_t j = 0; j < stops[i].size(); j++)
                if (stops[i][j] == item) at = static_cast<int>(i), side = static_cast<int>(j);
        const auto go = [&](int i, int j) {
            const auto& s = stops[static_cast<std::size_t>(std::clamp(i, 0, static_cast<int>(stops.size()) - 1))];
            item = s[static_cast<std::size_t>(std::clamp(j, 0, static_cast<int>(s.size()) - 1))];
        };
        if (!stops.empty() && at < 0 && item != ItemBack) go(0, 0);
        else if (item == ItemBack && k.down && !stops.empty()) go(0, 0);
        else if (at == 0 && k.up) item = ItemBack;
        else if (at >= 0 && (k.up || k.down)) go(at + (k.up ? -1 : 1), side);
        else if (at >= 0 && (k.left || k.right)) go(at, side + (k.left ? -1 : 1));
    }
    const float bz = 36.f * S;
    if (Round(d, ItemBack, Icon::Back, {size.x - 28.f * S - bz, 18.f * S}, bz, "Back", size.x) || k.back) {
        screen = Screen::Start;
        item = ItemFiles;
        return;
    }
    const float w = std::min(size.x - 112.f * S, 860.f * S), x = (size.x - w) * .5f;
    float y = 86.f * S;
    Look::Text(d, Face::Bold, 26.f * S, {x, y}, C(S_::Text), "Your game files");
    y += 52.f * S;
    int cards = 3;
    if (l.android_build) ++cards;
#if !defined(__ANDROID__) && !defined(__SWITCH__)
    ++cards;
    if (l.albw_native_saves) ++cards;
#endif
    const float about_h = 92.f * S, step = std::clamp((size.y - y - about_h) / static_cast<float>(cards), 46.f * S, 78.f * S), h = step - std::min(10.f * S, step * .13f);
    std::vector<std::vector<int>> now;
    std::string about;       // what is said of the card that the selection or the mouse is on
    unsigned about_color = S_::TextDim;
    struct Button_ { int id; std::string label; bool enabled = true; };
    enum Tone { Plain, Good, Bad };
    const auto card = [&](Icon icon, const std::string& name, const std::string& line, Tone tone, std::vector<Button_> buttons, const std::string& more, float part = -2.f) {
        const float ch = std::min(38.f * S, h - 8.f * S), iz = 24.f * S, tx = x + 20.f * S + iz + 16.f * S, mid = y + h * .5f;
        const ImVec2 a{x, y}, b{x + w, y + h};
        d->AddRectFilled(a, b, C(S_::Surface), 10.f * S);
        d->AddRect(a, b, C(S_::Border), 10.f * S, 0, Line());
        Look::DrawIcon(d, icon, {x + 20.f * S + iz * .5f, mid}, iz, C(S_::TextDim));
        float bx = b.x - 20.f * S;
        int hit = -1;
        std::vector<int> row;
        for (std::size_t i = buttons.size(); i-- > 0;) {
            const Button_& n = buttons[i];
            const float cw = std::max(120.f * S, Look::Measure(Face::SemiBold, 15.f * S, n.label).x + 28.f * S);
            bx -= cw;
            if (n.enabled) row.insert(row.begin(), n.id);
            if (Button(d, n.id, n.label, {bx, a.y + (h - ch) * .5f}, {cw, ch}, Look_::Secondary, Icon::None, 15.f * S, n.enabled)) hit = n.id;
            if (item == n.id && (Rows::Keyed() || about.empty()) && !more.empty()) about = more, about_color = tone == Bad ? S_::Bad : S_::TextDim;
            bx -= 10.f * S;
        }
        if (Hover(a, b) && !more.empty()) about = more, about_color = tone == Bad ? S_::Bad : S_::TextDim;
        if (!row.empty()) now.push_back(row);
        const float room = bx - 6.f * S - tx;
        const float up = part > -2.f ? 24.f * S : 20.f * S;
        Look::Text(d, Face::SemiBold, 15.f * S, {tx, mid - up}, C(S_::Text), Look::Fit(Face::SemiBold, 15.f * S, name, room));
        float lx = tx, lw = room;
        if (tone == Good) {
            Look::DrawIcon(d, Icon::Check, {lx + 7.f * S, mid - up + 30.f * S}, 15.f * S, C(S_::Good));
            lx += 20.f * S;
            lw -= 20.f * S;
        }
        Look::Text(d, Face::Regular, 13.f * S, {lx, mid - up + 22.f * S}, C(tone == Good ? S_::Text : tone == Bad ? S_::Bad : S_::TextDim), Look::Fit(Face::Regular, 13.f * S, line, lw));
        if (part > -2.f) Bar(d, {tx, y + h - 10.f * S}, room, part);
        y += step;
        return hit;
    };

    const bool game = !l.game.empty() && l.game_note.empty(), importing = l.import_progress >= 0.f;
    const std::string of = l.game.empty() || !l.game_note.empty() ? "The Legend of Zelda: A Link Between Worlds" : std::string("The Legend of Zelda: A Link Between Worlds (") + ReleaseName() + ")";
    // the game's file: your own copy
    {
        std::string more = "Your own copy of the game: a decrypted .3ds, .cci, .cxi or .zcci file, of the USA, European or Japanese release.";
#ifdef __SWITCH__
        more = "Your own copy of the game: put a decrypted .3ds, .cci, .cxi or .zcci file in switch/alinkbetweenscreens/user on the SD card, then start this again.";
#endif
        if (!l.game_note.empty()) more = l.game_note;
        const bool copies = importing && l.import_what == 0, failed = l.import_what == 0 && l.import_bad && !l.import_note.empty();
        std::vector<Button_> buttons;
#ifndef __SWITCH__
        buttons.push_back({ItemGame, game ? "Change" : "Choose", !importing && l.code != Code::Building});
#endif
        const std::string line = copies || failed ? l.import_note : l.game.empty() ? "Not chosen yet." : !l.game_note.empty() ? l.game_note : l.game;
        if (card(Icon::Box, of, line, failed || (!l.game.empty() && !game) ? Bad : game && !copies ? Good : Plain, buttons, failed ? l.import_note : more, copies ? l.import_progress : -2.f) == ItemGame)
            return Browse(l, false);
    }
    // the game's code, built from it once
    {
        static constexpr const char* states[] = {"Not built yet.", "Ready.", "Built by another version: build it again.", "Building", "The build failed.", "Built from another release: build it again."};
        const bool building = l.code == Code::Building, ready = l.code == Code::Ready, copies = importing && l.import_what == 1;
        std::string line = states[static_cast<int>(l.code)], more = "The game's code, made into a program for this computer from your copy: once, a few minutes. It stays on this computer.";
#ifdef __ANDROID__
        more = "The game's code, made into a program for this device from your copy: once, in about 10 minutes (longer on a slower one), and again when a new version needs it. You can use other apps meanwhile.";
#endif
        std::vector<Button_> buttons;
        if (building) {
            buttons.push_back({ItemCode, "Cancel"});
            if (!l.code_note.empty()) line = l.code_note;
        } else if (l.can_build) {
            buttons.push_back({ItemCode, l.code == Code::Missing ? "Build" : "Build again", game && !importing});
            if (!l.code_note.empty()) line = ready ? l.code_note : line + " " + l.code_note;
            if (l.code == Code::Failed && !l.code_note.empty()) more = l.code_note;
#ifdef __ANDROID__
            if (l.can_import_code) buttons.push_back({ItemAndroid, "From a PC", !importing});   // (one a PC built)
            if (copies || (l.import_what == 1 && !l.import_note.empty())) line = l.import_note;
#endif
            if (ready && !l.direct.empty()) more += " To play without this screen, start " + l.direct + " in the program's folder.";
        } else {   // the Switch, and an Android app without the build tools: a PC builds it
#ifdef __SWITCH__
            more = "Build it on a PC: in A Link Between Screens for Windows or Linux, choose the same game file and Build for Android under Game files (the Switch runs the same code). Copy the "
                   "recomp-android folder it makes (in its user/albw folder) to switch/alinkbetweenscreens/user/albw on the SD card, then start this again.";
#else
            more = "Build it on a PC: in A Link Between Screens for Windows or Linux, choose the same game file and Build for Android under Game files. Then put the recomp-android folder it makes (in its "
                   "user/albw folder) on this device and choose it here, or copy it into this app's user/albw folder.";
            if (l.can_import_code) buttons.push_back({ItemCode, ready ? "Import again" : "Import", !importing});
            if (copies || (l.import_what == 1 && !l.import_note.empty())) line = l.import_note;
#endif
        }
        const float part = building ? (l.progress >= 0.f ? l.progress : -1.f) : copies ? l.import_progress : -2.f;
        const int chosen = card(Icon::Chip, "The game's code", line, ready ? Good : building || copies || l.code == Code::Missing ? Plain : Bad, buttons, more, part);
        if (chosen == ItemAndroid) Act(Kind::LauncherImportCode);
        if (chosen == ItemCode)
            Act(building ? Kind::LauncherCancel : l.can_build ? Kind::LauncherBuild : Kind::LauncherImportCode);
    }
    if (l.android_build) {   // the Android app's, built here for it
        const std::string more = l.android_note.empty() ? "The Android app builds the game's code itself. For a Switch, or a phone that can't build it, this computer does, from the same game file: a few minutes, then copied there." : l.android_note;
        if (card(Icon::Chip, "The game's code for a Switch or a phone (optional)", l.android_note.empty() ? "Phones build it themselves; a Switch needs it from here." : l.android_note, Plain, {{ItemAndroid, "Build", game && l.code != Code::Building}}, more) == ItemAndroid)
            Act(Kind::LauncherBuildAndroid);
    }
    // saves from a 3DS or an emulator, in place of the ones here
    {
        const bool searching = l.saves == Saves::Searching;
#ifdef __ANDROID__
        const std::string from = "From a 3DS (a Checkpoint or JKSM backup) or an emulator (Azahar, Citra, Lime3DS): copy its save folder anywhere into the user folder over USB, then find it here.";
        const char* const find = "Find saves";
#elif defined(__SWITCH__)
        const std::string from = "From a 3DS (a Checkpoint or JKSM backup) or an emulator (Azahar, Citra, Lime3DS): copy its save folder anywhere into switch/alinkbetweenscreens/user on the SD card, then find it here.";
        const char* const find = "Find saves";
#else
        const std::string from = "From a 3DS (a Checkpoint or JKSM backup), an emulator (Citra, Lime3DS, Azahar) or albw-native: choose the folder they are in. You are asked before anything is replaced.";
        const char* const find = "Import";
#endif
        if (l.saves == Saves::Confirm) {
            static std::string asked;   // (the answer takes the selection when the question comes)
            if (asked != l.saves_from + l.saves_detail) asked = l.saves_from + l.saves_detail, item = ItemSaves;
            const int hit = card(Icon::Box, "Import these saves?", l.saves_detail, Plain, {{ItemSaves, "Import"}, {ItemSavesNo, "Cancel"}},
                                 "From " + l.saves_from + "\nThey replace all three files here. The current ones are kept in user/albw/save-backups.");
            if (hit >= 0) Act(hit == ItemSaves ? Kind::LauncherImportConfirm : Kind::LauncherImportCancel), item = ItemSaves;
        } else {
            const bool done = l.saves == Saves::Done, failed = l.saves == Saves::Failed;
            std::vector<Button_> buttons{{ItemSaves, find, !searching}};
#if !defined(__ANDROID__) && !defined(__SWITCH__)
            buttons.push_back({ItemSavesFolder, "Open folder"});
#endif
            const int hit = card(Icon::Box, "Saves from a 3DS or an emulator", l.saves == Saves::Idle ? "Yours here are in " + l.saves_folder : l.saves_note, done ? Good : failed ? Bad : Plain, buttons,
                                 failed ? l.saves_note : from, searching ? -1.f : -2.f);
            if (hit == ItemSaves) return Browse(l, true);
            if (hit == ItemSavesFolder) Act(Kind::LauncherSavesFolder);
        }
    }
    if (!l.stray_saves.empty() && l.saves != Saves::Confirm &&
        card(Icon::Box, "Newer saves in the old folder", "Last saved " + l.stray_saves + ".", Bad, {{ItemStray, "Import", l.saves != Saves::Searching}},
             "In version 1.0.0, loading an older save state made the game save in user/native-save/savedata, which it doesn't read. Import them to go on from there. You are asked before anything is replaced.") == ItemStray)
        Act(Kind::LauncherImportStray), item = ItemSaves;
#if !defined(__ANDROID__) && !defined(__SWITCH__)
    if (l.albw_native_saves && card(Icon::Box, "Saves from albw-native", "They are on this computer.", Plain, {{ItemAlbwNative, "Import", l.saves != Saves::Searching && l.saves != Saves::Confirm}},   // (#46)
                                    "The other PC port's saves, in place of the ones here. You are asked before anything is replaced.") == ItemAlbwNative)
        Act(Kind::LauncherImportAlbwNative);
    if (card(Icon::Folder, "Saves, settings, mods and logs", l.folder, Plain, {{ItemFolder, "Open"}}, "The user folder: everything of yours that A Link Between Screens keeps.") == ItemFolder) Act(Kind::LauncherFolder);
#else
    card(Icon::Folder, "Saves, settings, mods and logs", l.folder, Plain, {}, "");
#endif
    stops = std::move(now);
    y += 4.f * S;
    for (const std::string& line : Look::Wrap(Face::Regular, 13.5f * S, about, w - 8.f * S)) {
        if (y + 18.f * S > size.y - 6.f * S) break;
        Look::Text(d, Face::Regular, 13.5f * S, {x + 4.f * S, y}, C(about_color), line);
        y += 19.f * S;
    }
}

// The newer version: what is new in it, and the button for it; then how far it is
void Overlay::DrawUpdate(const LauncherSnapshot& l) {
    if (l.update == Update::None) {
        screen = Screen::Start;
        return;
    }
    ImDrawList* const d = ImGui::GetWindowDrawList();
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    Rows::Keys& k = *keys;
    const bool working = l.update == Update::Working;
    if (k.up) item = ItemBack;
    if (k.down && item == ItemBack) item = working ? ItemBack : ItemInstall;
    if (k.right && item == ItemInstall) item = ItemNews;
    if (k.left && item == ItemNews) item = ItemInstall;
    if (item != ItemBack && item != ItemInstall && item != ItemNews) item = ItemInstall;
    Brand(d);
    const float bz = 36.f * S;
    if (Round(d, ItemBack, Icon::Back, {size.x - 28.f * S - bz, 18.f * S}, bz, "Back", size.x) || k.back) {
        screen = Screen::Start;
        item = ItemUpdate;
        return;
    }
    const float w = std::min(size.x - 112.f * S, 820.f * S), x = (size.x - w) * .5f, bw = 200.f * S, bh = 48.f * S, px = 15.f * S;
    Look::Text(d, Face::Bold, 26.f * S, {x, 92.f * S}, C(S_::Text), "A Link Between Screens " + l.update_version);
    float y = 146.f * S;
    std::vector<std::pair<bool, std::string>> lines;   // (whether a point begins there)
    const int fit = std::max(0, static_cast<int>((size.y - 190.f * S - y) / (22.f * S)));
    for (const std::string& n : l.update_news) {
        const auto all = Look::Wrap(Face::Regular, px, n, w - 60.f * S);
        if (static_cast<int>(lines.size() + all.size()) > fit) break;
        for (std::size_t i = 0; i < all.size(); i++) lines.push_back({i == 0, all[i]});
    }
    if (!lines.empty()) {
        float h = 20.f * S;
        for (const auto& n : lines) h += n.first ? 28.f * S : 20.f * S;
        d->AddRectFilled({x, y}, {x + w, y + h}, C(S_::Surface), 10.f * S);
        d->AddRect({x, y}, {x + w, y + h}, C(S_::Border), 10.f * S, 0, Line());
        float ly = y + 8.f * S;
        for (const auto& [first, text] : lines) {
            if (first) ly += 6.f * S, d->AddCircleFilled({x + 25.f * S, ly + 9.f * S}, 3.f * S, C(S_::Gold), 16);
            Look::Text(d, Face::Regular, px, {x + 40.f * S, ly}, C(S_::Text), text);
            ly += first ? 22.f * S : 20.f * S;
        }
        y += h;
    }
    y += 24.f * S;
    if (!working) {
        const char* const label = !l.update_installable ? "Open its page" : l.update == Update::Failed ? "Try again" : "Update now";
        if (Button(d, ItemInstall, label, {x, y}, {bw, bh}, Look_::Primary, Icon::Download, 16.f * S)) Act(l.update_installable ? Kind::LauncherUpdate : Kind::LauncherUpdatePage);
        if (Button(d, ItemNews, "What's new, on GitHub", {x + bw + 16.f * S, y}, {bw * 1.15f, bh}, Look_::Secondary, Icon::None, 15.f * S)) Act(Kind::LauncherUpdatePage);
        y += bh + 16.f * S;
    } else {
        Look::Text(d, Face::SemiBold, 15.f * S, {x, y}, C(S_::Text), l.update_progress >= 0.f ? "Updating: " + std::to_string(static_cast<int>(l.update_progress * 100.f)) + "%" : std::string("Updating"));
        Bar(d, {x, y + 26.f * S}, w, l.update_progress >= 0.f ? l.update_progress : -1.f);
        y += 46.f * S;
    }
    for (const std::string& line : Look::Wrap(Face::Regular, 13.5f * S, l.update_note, w)) {
        Look::Text(d, Face::Regular, 13.5f * S, {x, y}, C(l.update == Update::Failed ? S_::Bad : S_::TextDim), line);
        y += 19.f * S;
    }
}

void Overlay::DrawHome(const LauncherSnapshot& l) {
    ImDrawList* const d = ImGui::GetWindowDrawList();
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    Rows::Keys& k = *keys;
    const bool newer = l.update != Update::None, game = !l.game.empty() && l.game_note.empty();
    const bool building = l.code == Code::Building, importing = l.import_progress >= 0.f;
    const bool sync = l.sync == LauncherSnapshot::Sync::Conflict || l.sync == LauncherSnapshot::Sync::Failed || l.sync == LauncherSnapshot::Sync::Offline;
    const bool discord = !l.discord.empty();
    const auto there = [&](int i) { return i == ItemUpdate ? newer : i == ItemSync ? sync : i == ItemDiscord ? discord : true; };
    if (item > ItemQuit || !there(item)) item = ItemPlay;
    // where each direction leads (the first of them that is there)
    enum Way { Up, Down, Left, Right };
    static constexpr struct { int from; Way way; int to; } ways[] = {
        {ItemPlay, Up, ItemSettings}, {ItemPlay, Down, ItemFiles}, {ItemFiles, Up, ItemPlay}, {ItemMods, Up, ItemPlay}, {ItemReport, Up, ItemPlay},
        {ItemFiles, Right, ItemMods}, {ItemMods, Left, ItemFiles}, {ItemMods, Right, ItemReport}, {ItemReport, Left, ItemMods},
        {ItemFiles, Down, ItemSync}, {ItemMods, Down, ItemSync}, {ItemReport, Down, ItemSync}, {ItemSync, Up, ItemMods},
        {ItemUpdate, Right, ItemDiscord}, {ItemUpdate, Right, ItemCoffee}, {ItemDiscord, Left, ItemUpdate}, {ItemDiscord, Right, ItemCoffee}, {ItemCoffee, Left, ItemDiscord}, {ItemCoffee, Left, ItemUpdate},
        {ItemCoffee, Right, ItemSettings}, {ItemSettings, Left, ItemCoffee}, {ItemSettings, Right, ItemQuit}, {ItemQuit, Left, ItemSettings},
        {ItemUpdate, Down, ItemPlay}, {ItemDiscord, Down, ItemPlay}, {ItemCoffee, Down, ItemPlay}, {ItemSettings, Down, ItemPlay}, {ItemQuit, Down, ItemPlay}};
    const bool pressed[] = {k.up, k.down, k.left, k.right};
    for (const auto& w : ways)
        if (item == w.from && pressed[w.way] && there(w.to)) {
            item = w.to;
            break;
        }

    const float hero = 168.f * S, title = 30.f * S, sub = 15.f * S, bw = 256.f * S, bh = 52.f * S, small = 13.5f * S;
    const float total = hero + 30.f * S + title * 1.25f + 10.f * S + sub + 30.f * S + bh + 14.f * S + 30.f * S;
    const float top = 70.f * S, bottom = size.y - 44.f * S, cx = size.x * .5f, text_w = std::min(size.x - 80.f * S, 760.f * S);
    float y = top + std::max(0.f, (bottom - top - total) * .5f);
    Look::Glow(d, {cx, y + hero * .56f}, hero * 1.75f, 0x2F7D3A, .42f);
    Look::Glow(d, {cx, y + hero * .56f}, hero * .95f, S_::Gold, .20f);
    Brand(d);
    Look::Triangle(d, {std::floor(cx - hero * .5f), std::floor(y)}, hero);
    y += hero + 30.f * S;
    Look::TextCentered(d, Face::Bold, title, cx, y, C(S_::Text), "A Link Between Worlds");
    y += title * 1.25f + 10.f * S;

    // what is played, or what is in the way
    std::string seed;
    {
        std::scoped_lock lock{mutex};
        for (const auto& s : randomizer.seeds) if (s.folder == randomizer.active) seed = s.title;
    }
    std::string say;
    unsigned color = S_::TextDim;
    if (importing) say = l.import_note;
    else if (l.place == LauncherSnapshot::Place::Moving) say = l.place_note;
    else if (l.game.empty()) {
#ifdef __SWITCH__
        say = "Put your own copy of the game (a decrypted .3ds, .cci, .cxi or .zcci file) in switch/alinkbetweenscreens/user on the SD card, then start this again.";
#else
        say = "Choose your own copy of the game: a decrypted .3ds, .cci, .cxi or .zcci file.";
#endif
        if (l.import_bad && !l.import_note.empty()) say = l.import_note, color = S_::Bad;
    } else if (!game) say = l.game_note, color = S_::Bad;
    else if (building) say = l.code_note.empty() ? "Building the game's code from your copy." : l.code_note;
    else if (l.code == Code::Failed && l.code_note == "Canceled.") say = "The build was canceled.";
    else if (l.code == Code::Failed) say = "The build failed. " + l.code_note, color = S_::Bad;
    else if (l.code != Code::Ready && !l.can_build) say = "The game's code comes from a PC: Game files says how.";
#ifdef __ANDROID__
    else if (l.code == Code::Missing) say = "The game's code is built once from your copy, in about 10 minutes. You can use other apps meanwhile.";
#else
    else if (l.code == Code::Missing) say = "The game's code is built once from your copy, in a few minutes. Then you can play.";
#endif
    else if (l.code != Code::Ready) say = "The game's code has to be built again for this version, in a few minutes.";
    else if (!seed.empty()) say = "Randomizer: " + seed, color = S_::Gold;
    else say = std::string("Running from your own copy (Nintendo 3DS, ") + ReleaseName() + ").";
    y = Centered(d, !seed.empty() && color == S_::Gold ? Face::SemiBold : Face::Regular, sub, cx, y, color, say, text_w) - sub * .35f + 30.f * S;

    // the button for the next thing to do
    const ImVec2 at{cx - bw * .5f, y}, area{bw, bh};
    const float px = 17.f * S;
    if (!game) {
#ifndef __SWITCH__
        if (Button(d, ItemPlay, "Choose the game", at, area, Look_::Primary, Icon::Folder, px, !importing)) return Browse(l, false);
#else
        Button(d, ItemPlay, "Play", at, area, Look_::Primary, Icon::Play, px, false);
#endif
    } else if (building) {
        if (Button(d, ItemPlay, "Cancel", at, area, Look_::Secondary, Icon::None, px)) Act(Kind::LauncherCancel);
    } else if (l.code != Code::Ready && l.can_build) {
        if (Button(d, ItemPlay, "Build the game's code", at, area, Look_::Primary, Icon::Chip, px)) Act(Kind::LauncherBuild);
    } else if (l.code != Code::Ready && l.can_import_code) {
        if (Button(d, ItemPlay, "Import the game's code", at, area, Look_::Primary, Icon::Chip, px, !importing)) Act(Kind::LauncherImportCode);
    } else if (Button(d, ItemPlay, "Play", at, area, Look_::Primary, Icon::Play, px, l.can_play)) {
        Act(Kind::LauncherPlay);
    }
    y += bh + 12.f * S;
    if (building || importing) {
        Bar(d, {cx - bw * .5f, y - 4.f * S}, bw, building ? l.progress : l.import_progress);
        y += 12.f * S;
    }
    struct Link { int item; const char* name; Icon icon; };
    static constexpr Link links[] = {{ItemFiles, "Game files", Icon::Folder}, {ItemMods, "Mods", Icon::Star}, {ItemReport, "Report a problem", Icon::Flag}};
    const auto wide = [&](const Link& n) { return Look::Measure(Face::SemiBold, small, n.name).x + 48.f * S; };
    float x = cx + 6.f * S;
    for (const Link& n : links) x -= (wide(n) + 12.f * S) * .5f;
    for (const Link& n : links) {
        if (Button(d, n.item, n.name, {x, y}, {wide(n), 30.f * S}, Look_::Ghost, n.icon, small)) {
            if (n.item == ItemFiles) screen = Screen::Files, item = ItemGame;
            else OpenTab(n.item == ItemMods ? TabMods : TabReport, false);
            return;
        }
        x += wide(n) + 12.f * S;
    }
    if (sync) {   // save sync asks something, or could not do its work
        y += 30.f * S + 10.f * S;
        const std::string text = l.sync == LauncherSnapshot::Sync::Conflict ? "Save sync: choose which save to keep" : "Save sync: " + l.sync_text;
        const float sw = std::min(size.x - 80.f * S, Look::Measure(Face::SemiBold, small, text).x + 36.f * S);
        if (Button(d, ItemSync, text, {cx - sw * .5f, y}, {sw, 32.f * S}, Look_::Secondary, Icon::None, small)) return OpenTab(TabGameplay, false);
    }
    if (!l.stray_saves.empty()) {   // newer saves than the game reads (LauncherSnapshot::stray_saves): said here, before Play
        y += (sync ? 40.f : 30.f + 10.f) * S;
        const std::string text = "Newer saves were found in the old folder (" + l.stray_saves + ")";
        const float sw = std::min(size.x - 80.f * S, Look::Measure(Face::SemiBold, small, text).x + 36.f * S);
        if (Button(d, ItemStray, text, {cx - sw * .5f, y}, {sw, 32.f * S}, Look_::Secondary, Icon::None, small)) {
            screen = Screen::Files, item = ItemStray;
            return;
        }
    }

    const float bz = 36.f * S, by = 18.f * S;
    float bx = size.x - 28.f * S - bz;
    if (Round(d, ItemQuit, Icon::Close, {bx, by}, bz, "Quit", size.x)) Act(Kind::Quit);
    bx -= bz + 10.f * S;
    if (Round(d, ItemSettings, Icon::Gear, {bx, by}, bz, "Settings", size.x)) return OpenTab(TabPrelaunch, false);
    bx -= bz + 10.f * S;
    if (Round(d, ItemCoffee, Icon::Heart, {bx, by}, bz, "Buy Me a Coffee", size.x)) Act(Kind::LauncherCoffee);
    if (discord) {
        bx -= bz + 10.f * S;
        if (Round(d, ItemDiscord, Icon::Discord, {bx, by}, bz, "Discord", size.x)) Act(Kind::LauncherDiscord);
    }
    if (newer) {
        const std::string name = l.update == Update::Working ? "Updating" : "Update to " + l.update_version;
        const float uw = Look::Measure(Face::SemiBold, 14.f * S, name).x + 52.f * S;
        if (Button(d, ItemUpdate, name, {bx - 14.f * S - uw, by}, {uw, bz}, Look_::Secondary, Icon::Download, 14.f * S)) {
            screen = Screen::Update;
            item = ItemInstall;
            return;
        }
    }
    const std::string version = l.version + (l.updates_by_recomplauncher ? ", kept up to date by RecompLauncher" : "");
    Look::Text(d, Face::Regular, 12.5f * S, {size.x - 28.f * S - Look::Measure(Face::Regular, 12.5f * S, version).x, size.y - 36.5f * S}, C(S_::TextFaint), version);
}

void Overlay::DrawStart(Edit& s, Rows::Keys& pressed) {
    ImDrawList* const d = ImGui::GetWindowDrawList();
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    S = StartScale(size.x, size.y);
    keys = &pressed;
    d->AddRectFilled({0.f, 0.f}, size, C(S_::Back));
    switch (screen) {
    case Screen::Files: DrawFiles(s.l); break;
    case Screen::Browse: DrawBrowser(s.l); break;
    case Screen::Update: DrawUpdate(s.l); break;
    default: DrawHome(s.l); break;
    }
    keys = nullptr;
    pressed = {};
}

} // namespace ALBW
