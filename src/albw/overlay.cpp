// Copyright 2026 aLinkBetweenScreens
// Licensed under GPLv2 or any later version
// Refer to the license.txt file included.

#include <algorithm>
#include <array>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <span>
#include <utility>
#ifndef ALBW_NATIVE
#include <QSettings>
#endif
#include <imgui.h>
#include <imgui_internal.h>
#include <backends/imgui_impl_vulkan.h>
#ifdef ALBW_OPENGL
#include <backends/imgui_impl_opengl3.h>
#endif
#include "common/logging/log.h"
#include "dump.h"   // (native/runtime: the game file's release)
#include "albw/button_glyphs.h"
#include "albw/cheats.h"
#include "albw/frame_rate.h"
#include "albw/game_font.h"
#include "albw/look.h"
#include "albw/overlay.h"
#include "albw/rows.h"
#include "coop_net.h"
#include "../../native/runtime/albw/coop.h"

extern "C" void albw_touchpad_draw(void* draw_list, void* font);   // the touch controls (native/runtime/albw/touch_controls.cpp, #45)
extern "C" int albw_touchpad_here(void);                            // ...on a phone or a tablet
#include "../../native/runtime/albw/coop_share.h"
#include "albw/presentation.h"

namespace ALBW {
namespace {

using Look::C;
using Look::Face;
namespace M = Look::Menu;

double Now() {
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}

struct LoaderData {
    VkInstance instance;
    PFN_vkGetInstanceProcAddr get_instance_proc_addr;
};

PFN_vkVoidFunction LoadVulkanFunction(const char* name, void* user_data) {
    const auto* data = static_cast<const LoaderData*>(user_data);
    return data->get_instance_proc_addr(data->instance, name);
}

void CheckResult(VkResult result) {
    if (result != VK_SUCCESS) {
        LOG_ERROR(Frontend, "Settings overlay Vulkan error {}", static_cast<int>(result));
    }
}

/// A control reminder: the game's buttons and the port's controls as tokens ({A}, {Touch}...),
/// named for the device in use (albw/button_glyphs.h Keys: the pad's labels or the keyboard's keys;
/// in the emulator-based build the 3DS names as the game's icons show them, and both devices').
struct ControlHint {
    const char* keys;
    const char* action;
};

// The game offers the map tools, file copy and delete only by touch (its buttons do nothing
// there); touch mode reaches them. (alinkbetweenscreens shows no help text beside its menus, 2026-11-17, the user: "we no longer
// need but I do want them to be re-worked": its D-pad works their touch buttons, and the pause map shows its buttons'
// icons on it, compositor.cpp PauseExtras; only touch mode's own controls are named.)
constexpr ControlHint PauseMapHints[] = {
    {"{R}", "Samus page"},
    {"{B}", "Back to the game"},
    {"{Touch}", "Touch mode: scan, map pins, info, settings"},
};
constexpr ControlHint PauseSamusHints[] = {
    {"{Stick}", "Choose an item"},
    {"{A}", "Read more"},
    {"{L}", "Map"},
    {"{B}", "Back to the game"},
};
constexpr ControlHint MapPinsHints[] = {
    {"{Touch}", "Touch mode: move the pins"},
    {"{B}", "Back to the map"},
};
constexpr ControlHint FileListHints[] = {
    {"{A}", "Open a file"},
    {"{Touch}", "Touch mode: copy or delete an open file"},
};
constexpr ControlHint FileOpenHints[] = {
    {"{Touch}", "Touch mode: copy or delete"},
    {"{B}", "Back to the files"},
};
constexpr ControlHint TouchHints[] = {
    {"{Move}", "Move"},
    {"{Tap}", "Tap; hold to drag"},
    {"{Leave}", "Leave touch mode"},
};
constexpr ControlHint MapPinsTouchHints[] = {
    {"{Move}", "Move"},
    {"Up", "The pins on the map (down: the buttons again)"},
    {"Hold {Tap} on a pin", "Drag it to the map, or to the bin to remove it"},
    {"{Leave}", "Leave touch mode"},
};
constexpr std::span<const ControlHint> HintSets[] = {
    PauseMapHints, PauseSamusHints, MapPinsHints, FileListHints,
    FileOpenHints, TouchHints,      MapPinsTouchHints,
};
enum HintSet { PauseMap, PauseSamus, MapPins, FileList, FileOpen, Touch, MapPinsTouch };

} // namespace

#ifndef ALBW_NATIVE
void PlayerSettings::Load(const QString& path) {
    QSettings file(path, QSettings::IniFormat);
    widescreen = file.value(QStringLiteral("widescreen"), widescreen).toBool();
    ultrawide = file.value(QStringLiteral("ultrawide"), ultrawide).toBool() && widescreen;   // never on without 16:9
    camera_zoom = std::clamp(file.value(QStringLiteral("camera_zoom"), camera_zoom).toFloat(),
                             CameraZoomMin, CameraZoomMax);
    hud_scale = file.value(QStringLiteral("hud_scale"), hud_scale).toFloat();
    hud_opacity = file.value(QStringLiteral("hud_opacity"), hud_opacity).toFloat();
    show_minimap = file.value(QStringLiteral("show_minimap"), show_minimap).toBool();
    minimap_size = file.value(QStringLiteral("minimap_size"), minimap_size).toFloat();
    minimap_opacity = file.value(QStringLiteral("minimap_opacity"), minimap_opacity).toFloat();
    minimap_brightness = file.value(QStringLiteral("minimap_brightness"), minimap_brightness).toFloat();
    show_counters = file.value(QStringLiteral("show_counters"), show_counters).toBool();
    show_abilities = file.value(QStringLiteral("show_abilities"), show_abilities).toBool();
    hud_within_16_9 = file.value(QStringLiteral("hud_within_16_9"), hud_within_16_9).toBool();
    show_hud = file.value(QStringLiteral("show_hud"), show_hud).toBool();
    hearts_size = std::clamp(file.value(QStringLiteral("hearts_size"), hearts_size).toFloat(), .5f, 1.f);
    {   // (as the native build's, native/runtime/albw/settings.cpp)
        const bool top = file.value(QStringLiteral("hearts_top"), true).toBool();
        const bool items = file.value(QStringLiteral("show_items"), true).toBool();
        const int counters = std::clamp(file.value(QStringLiteral("counters_place"), 0).toInt(), 0, 2);
        const std::array<int, 4> before{top ? 0 : 3, top ? 3 : 0, items ? 2 : -1, counters == 1 ? 0 : counters == 2 ? 2 : 1};
        static constexpr std::array<const char*, 4> keys{"hud_hearts", "hud_rupees", "hud_items", "hud_counters"};
        for (std::size_t i = 0; i < 4; i++) {
            const int v = file.value(QString::fromLatin1(keys[i]), before[i]).toInt();
            hud_place[i] = v >= -1 && v < 5 ? v : before[i];
        }
    }
    panel_scale = file.value(QStringLiteral("panel_scale"), panel_scale).toFloat();
    fit_pause = file.value(QStringLiteral("fit_pause"), fit_pause).toBool();
    menu_backdrop = file.value(QStringLiteral("menu_backdrop"), menu_backdrop).toFloat();
    control_hints = file.value(QStringLiteral("control_hints"), control_hints).toBool();
    menu_scale = file.value(QStringLiteral("menu_scale"), menu_scale).toFloat();
    show_fps = file.value(QStringLiteral("show_fps"), show_fps).toBool();
    frame_rate = file.value(QStringLiteral("frame_rate"), frame_rate).toInt();
    bloom = std::clamp(file.value(QStringLiteral("bloom"), bloom).toFloat(), 0.f, 1.f);
    hdr = file.value(QStringLiteral("hdr"), hdr).toBool();
    hdr_peak = file.value(QStringLiteral("hdr_peak"), hdr_peak).toFloat();
    hdr_paper = file.value(QStringLiteral("hdr_paper"), hdr_paper).toFloat();
    fxaa = file.value(QStringLiteral("fxaa"), fxaa).toBool();
    smooth_packs = file.value(QStringLiteral("smooth_packs"), smooth_packs).toBool();
    brightness = std::clamp(file.value(QStringLiteral("brightness"), brightness).toFloat(), .5f, 1.5f);
    contrast = std::clamp(file.value(QStringLiteral("contrast"), contrast).toFloat(), .5f, 1.5f);
    saturation = std::clamp(file.value(QStringLiteral("saturation"), saturation).toFloat(), .5f, 1.5f);
    stereo = std::clamp(file.value(QStringLiteral("stereo"), stereo).toInt(), 0, static_cast<int>(StereoNames.size()) - 1);
    stereo_depth = std::clamp(file.value(QStringLiteral("stereo_depth"), stereo_depth).toFloat(), StereoDepthMin, StereoDepthMax);
    stereo_swap = file.value(QStringLiteral("stereo_swap"), stereo_swap).toBool();
    if (std::find(FrameRate::Choices.begin(), FrameRate::Choices.end(), frame_rate) ==
        FrameRate::Choices.end()) {
        frame_rate = 60;
    }
    unlock_galleries = file.value(QStringLiteral("unlock_galleries"), unlock_galleries).toBool();
    unlock_fusion_mode =
        file.value(QStringLiteral("unlock_fusion_mode"), unlock_fusion_mode).toBool();
    unlock_hard_mode = file.value(QStringLiteral("unlock_hard_mode"), unlock_hard_mode).toBool();
    fusion_suit = file.value(QStringLiteral("fusion_suit"), fusion_suit).toBool();
    infinite_energy = file.value(QStringLiteral("infinite_energy"), infinite_energy).toBool();
    stop_timer = file.value(QStringLiteral("stop_timer"), stop_timer).toBool();
    infinite_lives = file.value(QStringLiteral("infinite_lives"), infinite_lives).toBool();
    invincible = file.value(QStringLiteral("invincible"), invincible).toBool();
    max_rupees = file.value(QStringLiteral("max_rupees"), max_rupees).toBool();
    infinite_missiles = file.value(QStringLiteral("infinite_missiles"), infinite_missiles).toBool();
    infinite_aeion = file.value(QStringLiteral("infinite_aeion"), infinite_aeion).toBool();
}

void PlayerSettings::Save(const QString& path) const {
    QSettings file(path, QSettings::IniFormat);
    file.setValue(QStringLiteral("widescreen"), widescreen);
    file.setValue(QStringLiteral("ultrawide"), ultrawide);
    file.setValue(QStringLiteral("camera_zoom"), camera_zoom);
    file.setValue(QStringLiteral("hud_scale"), hud_scale);
    file.setValue(QStringLiteral("hud_opacity"), hud_opacity);
    file.setValue(QStringLiteral("show_minimap"), show_minimap);
    file.setValue(QStringLiteral("minimap_size"), minimap_size);
    file.setValue(QStringLiteral("minimap_opacity"), minimap_opacity);
    file.setValue(QStringLiteral("minimap_brightness"), minimap_brightness);
    file.setValue(QStringLiteral("show_counters"), show_counters);
    file.setValue(QStringLiteral("show_abilities"), show_abilities);
    file.setValue(QStringLiteral("hud_within_16_9"), hud_within_16_9);
    file.setValue(QStringLiteral("show_hud"), show_hud);
    file.setValue(QStringLiteral("hearts_size"), hearts_size);
    file.setValue(QStringLiteral("hud_hearts"), hud_place[0]);
    file.setValue(QStringLiteral("hud_rupees"), hud_place[1]);
    file.setValue(QStringLiteral("hud_items"), hud_place[2]);
    file.setValue(QStringLiteral("hud_counters"), hud_place[3]);
    file.setValue(QStringLiteral("panel_scale"), panel_scale);
    file.setValue(QStringLiteral("fit_pause"), fit_pause);
    file.setValue(QStringLiteral("menu_backdrop"), menu_backdrop);
    file.setValue(QStringLiteral("control_hints"), control_hints);
    file.setValue(QStringLiteral("menu_scale"), menu_scale);
    file.setValue(QStringLiteral("show_fps"), show_fps);
    file.setValue(QStringLiteral("frame_rate"), frame_rate);
    file.setValue(QStringLiteral("bloom"), bloom);
    file.setValue(QStringLiteral("hdr"), hdr);
    file.setValue(QStringLiteral("hdr_peak"), hdr_peak);
    file.setValue(QStringLiteral("hdr_paper"), hdr_paper);
    file.setValue(QStringLiteral("fxaa"), fxaa);
    file.setValue(QStringLiteral("smooth_packs"), smooth_packs);
    file.setValue(QStringLiteral("brightness"), brightness);
    file.setValue(QStringLiteral("contrast"), contrast);
    file.setValue(QStringLiteral("saturation"), saturation);
    file.setValue(QStringLiteral("stereo"), stereo);
    file.setValue(QStringLiteral("stereo_depth"), stereo_depth);
    file.setValue(QStringLiteral("stereo_swap"), stereo_swap);
    file.setValue(QStringLiteral("unlock_galleries"), unlock_galleries);
    file.setValue(QStringLiteral("unlock_fusion_mode"), unlock_fusion_mode);
    file.setValue(QStringLiteral("unlock_hard_mode"), unlock_hard_mode);
    file.setValue(QStringLiteral("fusion_suit"), fusion_suit);
    file.setValue(QStringLiteral("infinite_energy"), infinite_energy);
    file.setValue(QStringLiteral("stop_timer"), stop_timer);
    file.setValue(QStringLiteral("infinite_lives"), infinite_lives);
    file.setValue(QStringLiteral("invincible"), invincible);
    file.setValue(QStringLiteral("max_rupees"), max_rupees);
    file.setValue(QStringLiteral("infinite_missiles"), infinite_missiles);
    file.setValue(QStringLiteral("infinite_aeion"), infinite_aeion);
}
#endif

PlayerSettings PlayerSettings::AsPlayed() const {
    PlayerSettings s = *this;
    if (s.aspect_5_3) s.aspect_4_3 = false;
    if (s.aspect_4_3 || s.aspect_5_3) {   // 4:3 mode: the 3DS's width; 5:3 mode: the 3DS's view (the player's widescreen settings kept for when it is off)
        s.widescreen = s.ultrawide = s.fill_16_10 = false;
    }
    if (!Presentation::original.load(std::memory_order_relaxed)) return s;
    // 3DS mode: the 3DS's 5:3 view at the game's own camera (the screens are video.c's, set by main.c at the start). The
    // two-screen layouts neither squeeze nor zoom the world's draws (albw_single), so a wider view or a zoom would only
    // widen the camera there. The video and texture settings stay the player's.
    s.widescreen = s.ultrawide = s.fill_16_10 = s.aspect_4_3 = false;
    s.camera_zoom = 1.f;
    return s;
}

void PlayerSettings::Publish() const {
    namespace P = Presentation;
    const PlayerSettings s = AsPlayed();
    P::widescreen = s.widescreen;
    P::ultrawide = s.ultrawide;
    P::fill_16_10 = s.fill_16_10;
    P::aspect_4_3 = s.aspect_4_3;
    P::zoom = s.camera_zoom;
    P::wide_culling = s.wide_culling;
    P::hud_scale = s.hud_scale;
    P::hud_opacity = s.hud_opacity;
    P::show_minimap = s.show_minimap;
    P::minimap_size = s.minimap_size;
    P::minimap_opacity = s.minimap_opacity;
    P::minimap_brightness = s.minimap_brightness;
    P::show_counters = s.show_counters;
    P::show_abilities = s.show_abilities;
    P::hud_within_16_9 = s.hud_within_16_9;
    P::show_hud = s.show_hud;
    P::hearts_size = s.hearts_size;
    P::corner_map = s.corner_map;
    P::corner_map_size = s.corner_map_size;
    P::corner_map_opacity = s.corner_map_opacity;
    P::map_pauses = s.map_pauses;
    P::straight_stick = s.straight_stick;
    P::hero_mode = s.hero_mode;
    P::seamless = s.seamless;
    P::around = s.around;
    P::living = s.living;
    P::touch_controls = s.touch_controls;
    P::touch_size = s.touch_size;
    P::touch_opacity = s.touch_opacity;
    for (std::size_t i = 0; i < s.hud_place.size(); i++) P::hud_place[i] = s.hud_place[i];
    for (std::size_t i = 0; i < s.hud_order.size(); i++) P::hud_rank[static_cast<std::size_t>(s.hud_order[i])] = static_cast<int>(i);
    for (std::size_t i = 0; i < s.tunics.size(); i++) {
        P::tunic_color[i] = Tunic::Target(s.tunics[i], static_cast<int>(i));
        P::cap_color[i] = Tunic::CapTarget(s.caps[i], s.tunics[i], static_cast<int>(i));
    }
    P::coop_enemies = s.online_enemies;
    P::panel_scale = s.panel_scale;
    P::fit_pause = s.fit_pause;
    P::menu_backdrop = s.menu_backdrop;
    P::bloom = s.bloom;
    P::hdr = s.hdr;
    P::hdr_peak = s.hdr_peak;
    P::hdr_paper = s.hdr_paper;
    P::fxaa = s.fxaa;
    P::smooth_packs = s.smooth_packs;
    P::brightness = s.brightness;
    P::contrast = s.contrast;
    P::saturation = s.saturation;
    P::stereo = s.stereo;
    P::stereo_depth = s.stereo_depth;
    P::stereo_swap = s.stereo_swap;
    FrameRate::target = s.frame_rate;
    Cheats::enabled = (s.unlock_galleries ? Cheats::Galleries : 0u) |
                      (s.unlock_fusion_mode ? Cheats::FusionMode : 0u) |
                      (s.unlock_hard_mode ? Cheats::HardMode : 0u) |
                      (s.fusion_suit ? Cheats::FusionSuit : 0u) |
                      (s.infinite_energy ? Cheats::InfiniteEnergy : 0u) |
                      (s.infinite_missiles ? Cheats::InfiniteMissiles : 0u) |
                      (s.infinite_aeion ? Cheats::InfiniteAeion : 0u) |
                      (s.stop_timer ? Cheats::StopTimer : 0u) |
                      (s.infinite_lives ? Cheats::InfiniteLives : 0u) |
                      (s.invincible ? Cheats::Invincible : 0u) |
                      (s.max_rupees ? Cheats::MaxRupees : 0u);
    Cheats::damage_taken = Cheats::DamageChoice(Cheats::DamageTakenChoices, s.damage_taken);
    Cheats::damage_dealt = Cheats::DamageChoice(Cheats::DamageDealtChoices, s.damage_dealt);
}

Overlay::Overlay() {
    context = ImGui::CreateContext();
    ImGui::SetCurrentContext(context);
    auto& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.LogFilename = nullptr;
    io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
    // (the settings and the start screen take the keys themselves, albw/rows.h: ImGui draws, and holds the text fields)
    ImGui::StyleColorsDark();
    ImGui::GetStyle().WindowBorderSize = 0.f;
    Look::LoadFonts(font_row, 0.f);
}

#ifdef __SWITCH__
extern "C" const void* albw_nx_font(size_t* size);   // the console's own font (native/runtime/nx.c)
#endif

extern "C" void video_menu_queue(int take);   // video.c: the graphics queue, shared with the game's renderer

/// The lettering made again when its size changed (the window's or the menu's size), once that has stayed the same for a moment:
/// letters made at another size and stretched are soft. At once when the game's own lettering was read. Between two frames.
void Overlay::FitFonts(float row, float start) {
    if (row != row_wanted || start != start_wanted) {
        row_wanted = row;
        start_wanted = start;
        font_steady = 0;
    } else if (font_steady < 15) {
        ++font_steady;
    }
    if (!Look::FontsOld() && ((row == font_row && start == font_start) || (fonts_fitted && font_steady < 15))) return;
    fonts_fitted = true;
    font_row = row;
    font_start = start;
#ifdef ALBW_OPENGL
    if (opengl) {
        ImGui_ImplOpenGL3_DestroyFontsTexture();   // (its NewFrame makes the new one)
        Look::LoadFonts(row, start);
        return;
    }
#endif
    Look::LoadFonts(row, start);
    video_menu_queue(1);
    ImGui_ImplVulkan_CreateFontsTexture();   // (waits for the frames drawn with the old one)
    video_menu_queue(0);
}

Overlay::~Overlay() {
    if (context) {
        ImGui::DestroyContext(context);
    }
}

void Overlay::SetVisible(bool show) {
    if (!show && launcher_active.load()) {
        return;   // the launcher is this menu: it stays open
    }
    visible = show;
    // Input goes back to the game only once the closing button is released (InputBridge).
    if (show) {
        Presentation::block_game_input = true;
    }
    if (!show) {
        // Persist anything changed while the menu was open.
        Act(OverlayAction::Kind::Player);
    }
}

void Overlay::ShowStartupHint() {
    hint_started = Now();
}

void Overlay::StartNamePrompt(const std::string& initial, int max_length) {
    {
        std::scoped_lock lock{mutex};
        name_text.fill(0);
        std::snprintf(name_text.data(), name_text.size(), "%s", initial.c_str());
        name_max = std::clamp(max_length, 1, static_cast<int>(name_text.size()) / 3 - 1);
    }
    name_state = 1;
    SetVisible(true);
}

int Overlay::NamePromptResult(std::string* name) {
    const int state = name_state.load();
    if (state < 2) return 0;
    {
        std::scoped_lock lock{mutex};
        if (name) *name = name_text.data();
    }
    name_state = 0;
    return state == 2 ? 1 : 2;
}

// The name box: the game's question on one of its boards, a field holding the name the game offered (typed with the keyboard; on a
// Steam Deck, Steam + X brings up Steam's keyboard), OK (Enter, A) and Cancel (Esc, B)
void Overlay::DrawNamePrompt(float k, bool appearing) {
    static int on = 0;           // 0 the name, 1 OK, 2 Cancel
    static std::string kept;     // (Escape would put back the name the field came up with)
    const ImVec2 view = ImGui::GetIO().DisplaySize;
    const Rows::Keys was = Rows::ReadKeys();
    bool ok = false, cancel = false;
    ImGui::SetNextWindowPos({0.f, 0.f});
    ImGui::SetNextWindowSize(view);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0.f, 0.f});
    ImGui::Begin("##nameprompt", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoNav);
    ImDrawList* const d = ImGui::GetWindowDrawList();
    const float w = std::min(560.f * k, view.x - 24.f * k), h = 236.f * k, px = 25.f * k;
    const ImVec2 a{std::floor((view.x - w) * .5f), std::floor((view.y - h) * .5f)}, b{a.x + w, a.y + h};
    Look::Board(d, a, b, k);
    Look::TextCentered(d, Face::Game, px * 1.1f, view.x * .5f, a.y + 22.f * k, C(M::Yellow), "Your name");
    const ImVec2 fa{a.x + 28.f * k, a.y + 62.f * k}, fb{b.x - 28.f * k, a.y + 106.f * k};
    const auto button = [&](int id, const char* label, ImVec2 p, ImVec2 q) {
        const bool over = Rows::Over(p, q);
        if (over && Rows::Clicked()) return true;
        const bool lit = Rows::Keyed() ? on == id : over;
        if (lit) Look::Plate(d, p, q, 7.f * k, k);
        else d->AddRectFilled(p, q, C(M::Row), 7.f * k), d->AddRect(p, q, C(M::Line), 7.f * k, 0, std::max(1.f, 1.3f * k));
        Look::TextCentered(d, Face::Game, px, (p.x + q.x) * .5f, (p.y + q.y - px) * .5f, C(lit ? M::Ink : M::White), label);
        return false;
    };
    {
        std::scoped_lock lock{mutex};
        if (appearing) on = 0;
        const bool typing_now = ImGui::GetInputTextState(ImGui::GetActiveID()) != nullptr;
        d->AddRectFilled(fa, fb, C(M::RowValue), 7.f * k);
        d->AddRect(fa, fb, C(on == 0 ? M::Yellow : M::Line), 7.f * k, 0, std::max(1.f, (on == 0 ? 2.f : 1.3f) * k));
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {0.f, 0.f});
        for (const ImGuiCol c : {ImGuiCol_FrameBg, ImGuiCol_FrameBgHovered, ImGuiCol_FrameBgActive}) ImGui::PushStyleColor(c, IM_COL32(0, 0, 0, 0));
        ImGui::PushStyleColor(ImGuiCol_Text, C(M::White));
        ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, C(M::Green, .8f));
        ImGui::SetCursorScreenPos({fa.x + 14.f * k, std::floor((fa.y + fb.y - ImGui::GetFontSize()) * .5f)});
        ImGui::SetNextItemWidth(fb.x - fa.x - 28.f * k);
        // (name_max counts letters, as the game does: an accented one or a kana takes two or three bytes)
        const auto fit = [](ImGuiInputTextCallbackData* data) {
            int at = 0, letters = 0;
            const int most = *static_cast<const int*>(data->UserData);
            while (at < data->BufTextLen) {
                if ((data->Buf[at] & 0xC0) != 0x80 && ++letters > most) { data->DeleteChars(at, data->BufTextLen - at); break; }
                at++;
            }
            return 0;
        };
        if (appearing || (!typing_now && on == 0 && was.accept)) ImGui::SetKeyboardFocusHere();
        if (ImGui::InputText("##name", name_text.data(), name_text.size(), ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CallbackEdit | ImGuiInputTextFlags_AutoSelectAll, fit, &name_max)) ok = true;
        if (ImGui::IsItemActive()) on = 0, kept = name_text.data();
        else if (ImGui::IsItemDeactivated() && !ok) std::snprintf(name_text.data(), name_text.size(), "%s", kept.c_str());
        ImGui::PopStyleColor(5);
        ImGui::PopStyleVar();
        if (typing_now) {   // the pad while the field is typed in: its choosing button takes the name, a direction goes to the buttons
            if (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) && !appearing) ok = true;
            if (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceDown, false) || ImGui::IsKeyPressed(ImGuiKey_Escape, false)) cancel = true;
            if (ImGui::IsKeyPressed(ImGuiKey_GamepadDpadDown, false) || ImGui::IsKeyPressed(ImGuiKey_GamepadLStickDown, false) || ImGui::IsKeyPressed(ImGuiKey_DownArrow, false)) {
                ImGui::ClearActiveID();
                on = 1;
            }
        } else {
            if (was.up) on = 0;
            if (was.down && on == 0) on = 1;
            if (on && was.right) on = 2;
            if (on && was.left) on = 1;
            if (was.accept && on) (on == 1 ? ok : cancel) = true;
            if (was.back) cancel = true;
        }
    }
    const std::string help = "Up to " + std::to_string(name_max) + " letters. On a Steam Deck, Steam + X opens a keyboard.";
    Look::TextCentered(d, Face::Game, 20.f * k, view.x * .5f, a.y + 122.f * k, C(M::Dim), Look::Fit(Face::Game, 20.f * k, help, w - 40.f * k));
    const float half = (fb.x - fa.x - 16.f * k) * .5f, y = a.y + 168.f * k;
    if (button(1, "OK", {fa.x, y}, {fa.x + half, y + 42.f * k})) ok = true;
    if (button(2, "Cancel", {fb.x - half, y}, {fb.x, y + 42.f * k})) cancel = true;
    ImGui::End();
    ImGui::PopStyleVar();
    if (ok || cancel) {
        {
            std::scoped_lock lock{mutex};
            if (ok && !name_text[0]) ok = false, cancel = true;   // (an empty name: as Cancel)
        }
        name_state = ok ? 2 : 3;
        visible = false;   // (as SetVisible(false), without saving settings: nothing of them changed)
    }
}

void Overlay::SetEmulatorSettings(const EmulatorSettings& settings) {
    std::scoped_lock lock{mutex};
    emulator = settings;
}

void Overlay::SetPlayerSettings(const PlayerSettings& settings) {
    std::scoped_lock lock{mutex};
    player = settings;
    player.Publish();
}

PlayerSettings Overlay::GetPlayerSettings() {
    std::scoped_lock lock{mutex};
    return player;
}

void Overlay::Push(const Event& event) {
    std::scoped_lock lock{mutex};
    events.push_back(event);
}

void Overlay::Key(int key, bool down) {
    Push({Event::Type::Key, key, down, 0.f, 0.f});
}

void Overlay::Analog(int key, bool down, float value) {
    Push({Event::Type::Analog, key, down, value, 0.f});
}

void Overlay::MousePosition(float x, float y) {
    Push({Event::Type::Position, 0, false, x, y});
}

void Overlay::MouseButton(int button, bool down) {
    Push({Event::Type::Button, button, down, 0.f, 0.f});
}

void Overlay::MouseWheel(float delta) {
    Push({Event::Type::Wheel, 0, false, 0.f, delta});
}

void Overlay::Text(const char* utf8) {
    std::scoped_lock lock{mutex};
    while (utf8 && *utf8) {
        unsigned int c = 0;
        const int n = ImTextCharFromUtf8(&c, utf8, nullptr);
        if (n <= 0) break;
        utf8 += n;
        events.push_back({Event::Type::Text, static_cast<int>(c), false, 0.f, 0.f});
    }
}

std::vector<OverlayAction> Overlay::TakeActions() {
    std::scoped_lock lock{mutex};
    return std::exchange(actions, {});
}

void Overlay::Act(OverlayAction::Kind kind, int value, std::string text) {
    std::scoped_lock lock{mutex};
    actions.push_back({kind, emulator, value, std::move(text)});
}

void Overlay::SetLauncher(const LauncherSnapshot& snapshot) {
    {
        std::scoped_lock lock{mutex};
        launcher = snapshot;
    }
    launcher_active = snapshot.active;
    if (snapshot.active) {
        visible = true;
    }
}

void Overlay::SetControls(const ControlsSnapshot& snapshot) {
    std::scoped_lock lock{mutex};
    controls = snapshot;
}

void Overlay::SetMods(const ModsSnapshot& snapshot) {
    std::scoped_lock lock{mutex};
    mods = snapshot;
}

void Overlay::SetRandomizer(const Randomizer::Snapshot& snapshot) {
    std::scoped_lock lock{mutex};
    randomizer = snapshot;
}

void Overlay::SetFps60(int state, const std::string& note, bool installed) {
    std::scoped_lock lock{mutex};
    mods.fps60_state = state;
    mods.fps60_note = note;
    mods.fps60_installed = installed;
}

void Overlay::PlayerChanged(bool layout) {
    std::scoped_lock lock{mutex};
    player.Publish();
    if (layout) {
        actions.push_back({OverlayAction::Kind::Layout, emulator});
    }
}

void Overlay::EmulatorChanged() {
    std::scoped_lock lock{mutex};
    actions.push_back({OverlayAction::Kind::Emulator, emulator});
}

void Overlay::Init(const OverlayHook::VulkanContext& vulkan) {
    ImGui::SetCurrentContext(context);
    LoaderData loader{vulkan.instance, vulkan.get_instance_proc_addr};
    if (!ImGui_ImplVulkan_LoadFunctions(vulkan.api_version, LoadVulkanFunction, &loader)) {
        LOG_ERROR(Frontend, "Settings overlay: Vulkan functions unavailable");
        return;
    }
    ImGui_ImplVulkan_InitInfo info{};
    info.ApiVersion = vulkan.api_version;
    info.Instance = vulkan.instance;
    info.PhysicalDevice = vulkan.physical_device;
    info.Device = vulkan.device;
    info.QueueFamily = vulkan.queue_family;
    info.Queue = vulkan.queue;
    info.RenderPass = vulkan.render_pass;
    if (!vulkan.render_pass) {
        // alinkbetweenscreens draws its presentation with dynamic rendering
        info.UseDynamicRendering = true;
        info.PipelineRenderingCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO_KHR;
        info.PipelineRenderingCreateInfo.colorAttachmentCount = 1;
        info.PipelineRenderingCreateInfo.pColorAttachmentFormats = &vulkan.color_format;
    }
    info.MinImageCount = 2;
    // One spare vertex buffer set beyond the frames the presenter keeps in flight.
    info.ImageCount = std::max(3u, vulkan.image_count + 1);
    info.DescriptorPoolSize = 8;
    info.CheckVkResultFn = CheckResult;
    if (!ImGui_ImplVulkan_Init(&info)) {
        LOG_ERROR(Frontend, "Settings overlay: initialization failed");
        return;
    }
    {
        // Upload the font now; NewFrame would otherwise submit from inside command recording.
        std::scoped_lock lock{*vulkan.queue_mutex};
        ImGui_ImplVulkan_CreateFontsTexture();
    }
    backend_ready = true;
    previous_time = Now();
}

void Overlay::InitOpenGL() {
#ifdef ALBW_OPENGL
    ImGui::SetCurrentContext(context);
    if (!ImGui_ImplOpenGL3_Init("#version 330 core")) {
        LOG_ERROR(Frontend, "Settings overlay: OpenGL initialization failed");
        return;
    }
    opengl = true;
    backend_ready = true;
    previous_time = Now();
#endif
}

void Overlay::Shutdown() {
    if (!backend_ready) {
        return;
    }
    ImGui::SetCurrentContext(context);
#ifdef ALBW_OPENGL
    if (opengl) {
        ImGui_ImplOpenGL3_Shutdown();
        opengl = backend_ready = false;
        return;
    }
#endif
    ImGui_ImplVulkan_Shutdown();
    backend_ready = false;
}

void Overlay::Draw(VkCommandBuffer command, std::uint32_t width, std::uint32_t height) {
    if (!backend_ready || opengl) {
        return;
    }
    BuildFrame(width, height, ImGui_ImplVulkan_NewFrame);
    ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), command);
}

void Overlay::DrawOpenGL(std::uint32_t width, std::uint32_t height) {
#ifdef ALBW_OPENGL
    if (!backend_ready || !opengl) {
        return;
    }
    BuildFrame(width, height, ImGui_ImplOpenGL3_NewFrame);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
#else
    (void)width;
    (void)height;
#endif
}

/// Over the dark screen while the renderer builds its saved shaders again (native/runtime/pica_vk.c: once after an update whose
/// shaders changed, or a driver update; up to two minutes on a Steam Deck), how far it is
extern "C" int pica_vk_preload_progress(int* done, int* all);
static void DrawShaderBuild(float k, float width, float height) {
    int done = 0, all = 0;
    if (!pica_vk_preload_progress(&done, &all) || all <= 0) return;
    const float part = std::clamp(static_cast<float>(done) / static_cast<float>(all), 0.f, 1.f);
    ImDrawList* const d = ImGui::GetForegroundDrawList();
    const float w = std::min(width * .86f, 560.f * k), h = 196.f * k, cx = width * .5f, bar = 16.f * k;
    const ImVec2 a{std::floor((width - w) * .5f), std::floor((height - h) * .5f)}, b{a.x + w, a.y + h};
    Look::Board(d, a, b, k);
    Look::TextCentered(d, Face::Game, 27.f * k, cx, a.y + 24.f * k, C(M::Yellow), "Preparing the shaders");
    const ImVec2 ba{a.x + 30.f * k, a.y + 66.f * k}, bb{b.x - 30.f * k, ba.y + bar};
    d->AddRectFilled(ba, bb, C(M::RowValue), bar * .5f);
    if (part > 0.f) d->AddRectFilled(ba, {ba.x + std::max(bar, (bb.x - ba.x) * part), bb.y}, C(M::Green), bar * .5f);
    d->AddRect(ba, bb, C(M::Line), bar * .5f, 0, std::max(1.f, 1.3f * k));
    Look::TextCentered(d, Face::Game, 25.f * k, cx, bb.y + 10.f * k, C(M::White), std::to_string(static_cast<int>(part * 100.f)) + "%");
    const float px = 19.f * k;
    Look::TextCentered(d, Face::Game, px, cx, bb.y + 46.f * k, C(M::Dim), Look::Fit(Face::Game, px, "Only the first time after an update or a driver update.", w - 30.f * k));
    Look::TextCentered(d, Face::Game, px, cx, bb.y + 68.f * k, C(M::Dim), Look::Fit(Face::Game, px, "The game starts as soon as this is done.", w - 30.f * k));
}

void Overlay::BuildFrame(std::uint32_t width, std::uint32_t height, void (*new_frame)()) {
    ImGui::SetCurrentContext(context);
    auto& io = ImGui::GetIO();
    io.DisplaySize = {static_cast<float>(width), static_cast<float>(height)};
    const double now = Now();
    io.DeltaTime = static_cast<float>(std::clamp(now - previous_time, 1e-5, .25));
    previous_time = now;

    // The game's own frames: the display refreshes at least twice per frame at 30 FPS.
    const std::uint64_t frames = FrameRate::game_frames.load(std::memory_order_relaxed);
    if (now - fps_started >= 1.0) {
        fps = static_cast<float>(static_cast<double>(frames - fps_frames) / (now - fps_started));
        fps_frames = frames;
        fps_started = now;
    }

    const bool show = visible.load();
    bool pad_pressed = false;   // a controller's button down since the last frame
    {
        std::scoped_lock lock{mutex};
        for (const auto& event : events) {
            switch (event.type) {
            case Event::Type::Key:
                io.AddKeyEvent(static_cast<ImGuiKey>(event.code), event.down);
                pad_pressed |= event.down && event.code >= ImGuiKey_GamepadStart && event.code <= ImGuiKey_GamepadR3;
                break;
            case Event::Type::Analog:
                io.AddKeyAnalogEvent(static_cast<ImGuiKey>(event.code), event.down, event.x);
                break;
            case Event::Type::Position:
                io.AddMousePosEvent(event.x, event.y);
                break;
            case Event::Type::Button:
                io.AddMouseButtonEvent(event.code, event.down);
                break;
            case Event::Type::Wheel:
                io.AddMouseWheelEvent(0.f, event.y);
                break;
            case Event::Type::Text:
                io.AddInputCharacter(static_cast<unsigned int>(event.code));
                break;
            }
        }
        events.clear();
    }
    if (!show) {
        io.ClearInputKeys();
        io.AddMouseButtonEvent(0, false);
    }

    // Sizes follow the view: the settings are designed at 1280 by 720, what is over the game at 1080 lines; both with the Menu
    // size setting. The Switch's screen is seen from closer, and a phone's touched.
    const float w = static_cast<float>(width), h = static_cast<float>(height), size = GetPlayerSettings().menu_scale / 1.34f;
    const bool fingers = ButtonGlyphs::device.load() == ButtonGlyphs::TouchScreen;
    const float k = std::min(h / 720.f, w / 1280.f) * size * (SwitchMenu() ? 1.15f : fingers ? 1.2f : 1.f);
    const float scale = std::min(std::clamp(h / 1080.f, .6f, 3.f) * size * 1.34f, std::min(w / 820.f, h / 740.f));
    const bool launching = launcher_active.load();   // the launcher: no game behind the menu
#ifdef ALBW_NATIVE
    if (static bool read = false; !launching && !read) read = GameFont::ReadGame();   // (its file is open by now)
#endif
    FitFonts(std::max(10.f, std::round(k * 25.f)), launching ? std::round(StartScale(w, h) * 20.f) / 20.f : 0.f);
    io.FontGlobalScale = k * 23.f / ImGui::GetIO().FontDefault->FontSize;   // (the text fields': a row's value)

    if (pad_pressed) {
        static const bool trace = std::getenv("PWR_INPUT_TRACE") != nullptr;
        if (trace) std::fprintf(stderr, "overlay: pad press, visible %d\n", show);
    }
    new_frame();
    ImGui::NewFrame();
    int built = 0, to_build = 0;
    const bool building = !launching && pica_vk_preload_progress(&built, &to_build);   // (nothing to press while the shaders are built)
    if (!launching && !building) {
        DrawHint(k, w, h);
    }
    if (!show && !building) {
        DrawControlHints(static_cast<float>(width), static_cast<float>(height));
    }
    if (!show && !launching && !building) {   // phones and tablets: the touch controls
        albw_touchpad_draw(ImGui::GetBackgroundDrawList(), Look::FontFor(Face::Game, k * 50.f));
    }
    if (!launching) DrawCoop(k, w, h);
    if (!launching) DrawShaderBuild(k, w, h);
    if (const PlayerSettings p = GetPlayerSettings(); p.show_fps && !launching) {
        DrawFps(p, scale, k, w, h);
    } else {
        fps_bottom = 0.f;
    }
    if (show) {
        if (!was_visible) ImGui::SetNextWindowFocus();
        if (name_state.load() == 1) DrawNamePrompt(k, !was_visible);
        else DrawMenu(k, !was_visible);
    }
    if (!show && !launching) DrawToast(k, w);
    was_visible = show;
    typing.store(show && ImGui::GetIO().WantTextInput);
    ImGui::Render();
}

void Overlay::DrawHint(float k, float width, float height) {
    const double started = hint_started.load();
    if (started < 0.0) {
        return;
    }
    // Hold while the title comes up, then fade out over two seconds, as in DekUI.
    const float t = static_cast<float>(previous_time - started);
    const float fade = std::clamp((t - 7.f) / 2.f, 0.f, 1.f);
    const float alpha = 1.f - fade * fade * (3.f - 2.f * fade);
    if (alpha <= 0.f) {
        hint_started = -1.0;
        return;
    }
    // aLinkBetweenScreens: the title's own "Press A to Start!" is on the touch screen, which is not shown: the hint says it, with
    // the button of the device in use (ButtonGlyphs::Keys: Enter on the keyboard)
    const std::string hint = ButtonGlyphs::device.load() == ButtonGlyphs::TouchScreen ? "Tap to start        Menu: settings"
                             : ButtonGlyphs::Keys("Press {Choose} to start        F1 or Back + Start: settings");
    const float px = std::min(24.f * k, 24.f * k * width * .8f / std::max(1.f, Look::Measure(Face::Game, 24.f * k, hint).x));
    const ImVec2 text = Look::Measure(Face::Game, px, hint);
    const ImVec2 a{18.f * k, height - 18.f * k - text.y - 14.f * k}, b{a.x + text.x + 28.f * k, height - 18.f * k};
    ImDrawList* const d = ImGui::GetForegroundDrawList();
    d->AddRectFilled(a, b, C(M::Card, .88f * alpha), 8.f * k);
    d->AddRect(a, b, C(M::Line, alpha), 8.f * k, 0, std::max(1.f, 1.2f * k));
    Look::Text(d, Face::Game, px, {a.x + 14.f * k, a.y + 7.f * k}, C(M::White, alpha), hint);
}

// ---- online co-op (native/runtime/coop_net.cpp, albw/coop.cpp) ----
/// Over the game: the others' names over their Links (an arrow at the edge for one out of view), who came and went, and
/// the room's code while its host waits for someone
void Overlay::DrawCoop(float k, float width, float height) {
    if (!CoopNet::Active() && coop_notices.empty()) return;
    auto* draw = ImGui::GetBackgroundDrawList();
    const auto text = [&](float size, ImVec2 at, ImU32 color, const std::string& s, float alpha) {
        const ImU32 shade = IM_COL32(20, 10, 4, static_cast<int>(230 * alpha));
        const float o = std::max(1.f, size * .055f);
        for (int i = 0; i < 8; ++i) Look::Text(draw, Face::Game, size, {at.x + o * std::cos(i * .785f), at.y + o * std::sin(i * .785f)}, shade, s);
        Look::Text(draw, Face::Game, size, at, color, s);
    };
    const CoopNet::Status st = CoopNet::GetStatus();
    if (GetPlayerSettings().online_names) {
        for (const Coop::Tag& t : Coop::Tags(width, height)) {
            const float size = std::max(height * .031f, 14.f), alpha = t.paused ? .55f : t.on_screen ? 1.f : .8f;
            const std::string label = t.paused ? t.name + " (paused)" : t.name;
            const ImVec2 w = Look::Measure(Face::Game, size, label);
            // (his tunic's color, lightened so a dark one still reads)
            const auto light = [&](int shift) { const float c = static_cast<float>(t.color >> shift & 255); return static_cast<int>(c + (255.f - c) * .68f); };
            const ImU32 color = IM_COL32(light(16), light(8), light(0), static_cast<int>(255 * alpha));
            const float x = std::clamp(t.x - w.x * .5f, 4.f, std::max(4.f, width - w.x - 4.f)), y = std::clamp(t.on_screen ? t.y - w.y : t.y - w.y * .5f, 4.f, height - w.y - 4.f);
            text(size, {x, y}, color, label, alpha);
            if (!t.on_screen) {   // the way to him
                const float a = std::atan2(t.dy * height, t.dx * width), r = size * .42f;
                const ImVec2 c{x + w.x * .5f + std::cos(a) * (w.x * .5f + size * .7f), y + w.y * .5f + std::sin(a) * (w.y * .5f + size * .5f)};
                const auto at = [&](float d, float k) { return ImVec2{c.x + std::cos(a + d) * r * k, c.y + std::sin(a + d) * r * k}; };
                draw->AddTriangleFilled(at(0.f, 1.f), at(2.5f, 1.f), at(-2.5f, 1.f), color);
            }
        }
    }
    for (std::string s; !(s = CoopNet::TakeNotice()).empty();) coop_notices.push_back({previous_time + 5.0, s});
    while (!coop_notices.empty() && coop_notices.front().first < previous_time) coop_notices.pop_front();
    float y = height * .16f;
    const auto card = [&](const std::string& s, float size, float alpha) {
        const ImVec2 w = Look::Measure(Face::Game, size, s);
        const float pad = size * .55f;
        const ImVec2 a{(width - w.x) * .5f - pad, y}, b{(width + w.x) * .5f + pad, y + w.y + pad};
        draw->AddRectFilled(a, b, C(M::Card, .9f * alpha), 7.f * k);
        draw->AddRect(a, b, C(M::Line, alpha), 7.f * k, 0, std::max(1.f, 1.2f * k));
        Look::Text(draw, Face::Game, size, {a.x + pad, a.y + pad * .5f}, C(M::White, alpha), s);
        y = b.y + pad * .6f;
    };
    if (st.phase == CoopNet::InRoom && st.host && CoopNet::OthersHere() == 0) {
        const std::string& give = st.mode == CoopNet::Address ? st.address : st.code;
        if (!give.empty()) card((st.mode == CoopNet::Address ? "Your address  " : "Room code  ") + give, 24.f * k, 1.f);
    }
    for (const auto& n : coop_notices) card(n.second, 21.f * k, static_cast<float>(std::clamp((n.first - previous_time) * 2.0, 0.0, 1.0)));
}

void Overlay::DrawControlHints(float width, float height) {
    namespace P = Presentation;
    // (not a menu that no Start press opened: the game's own screen over play, whose buttons are not the pause menu's)
    const bool menu = static_cast<P::Bottom>(P::bottom.load()) == P::Bottom::Menu &&
                      P::panel_visible.load() && !P::menu_unasked.load();
    const auto page = static_cast<P::Page>(P::page.load());
    // The menu's "Menu help text" option turns off every set, touch mode's too. (alinkbetweenscreens has no such option: touch
    // mode's, the only set it shows, is always on.)
#ifdef ALBW_NATIVE
    const bool enabled = true;
#else
    const bool enabled = GetPlayerSettings().control_hints;
#endif
    int set = -1;
    if (enabled && P::touch_mode.load()) {
        set = menu && page == P::Page::MapPins && !P::world_map.load() ? MapPinsTouch : Touch;
    } else if (enabled && menu) {
#ifdef ALBW_NATIVE
        (void)page;   // (alinkbetweenscreens: its menus' buttons are on them; touch mode's alone are named)
#else
        switch (page) {
        case P::Page::PauseMap:
            set = PauseMap;
            break;
        case P::Page::PauseSamus:
            set = PauseSamus;
            break;
        case P::Page::MapPins:
            set = MapPins;
            break;
        case P::Page::FileList:
            set = FileList;
            break;
        case P::Page::FileOpen:
            set = FileOpen;
            break;
        default:
            break;
        }
#endif
    }
    // Fade in and out with the panel, keeping the last set while fading out.
    const float step = ImGui::GetIO().DeltaTime * 6.f;
    hint_alpha = std::clamp(hint_alpha + (set >= 0 ? step : -step), 0.f, 1.f);
    if (set >= 0) {
        hint_set = set;
    }
    const float x1 = static_cast<float>(P::panel_x1.load());
    const float y1 = static_cast<float>(P::panel_y1.load());
    if (hint_alpha <= 0.f || hint_set < 0 || x1 <= 0.f) {
        return;
    }

    // A column beside the panel, sized by the view so it fits in the room the 4:3 panel leaves
    // in a 16:9 view; over the view's corner when the window has no room beside it.
    const float size = std::clamp(height * .026f, 14.f, 72.f);
    const float pad = size * .6f;
    const float gap = size * .5f;
    const float room = width - x1 - 2.f * gap;
    const bool beside = room >= size * 6.f;
    const float box_w = beside ? std::min(room, size * 13.f) : std::min(width - 2.f * gap, size * 15.f);
    const float text_w = box_w - 2.f * pad;
    ImFont* const font = Look::FontFor(Face::Game, size);
    const auto hints = HintSets[hint_set];
    std::vector<std::string> keys;
    for (const auto& hint : hints) {
        keys.push_back(ButtonGlyphs::Keys(hint.keys));
    }
    float box_h = pad * 2.f;
    for (std::size_t i = 0; i < hints.size(); ++i) {
        box_h += font->CalcTextSizeA(size, FLT_MAX, text_w, keys[i].c_str()).y +
                 font->CalcTextSizeA(size, FLT_MAX, text_w, hints[i].action).y + size * .5f;
    }
    box_h -= size * .5f;
    const float x = beside ? x1 + gap : width - gap - box_w;
    float y = std::min(y1, height) - gap - box_h;
    // over the panel (fitted to the window, or a narrow window): above its bottom bar (the touch screen's last
    // 30 of its 240 lines), so the box is not over the buttons there
    const float y0 = static_cast<float>(P::panel_y0.load());
    if (!beside && x < x1 && y1 > y0) {
        y = std::min(y, y0 + (y1 - y0) * (210.f / 240.f) - gap - box_h);
    }

    const auto alpha = [this](int value) { return static_cast<int>(value * hint_alpha); };
    auto* draw = ImGui::GetForegroundDrawList();
    draw->AddRectFilled({x, y}, {x + box_w, y + box_h}, IM_COL32(42, 25, 13, alpha(225)),
                        size * .3f);
    draw->AddRectFilled({x, y + size * .4f}, {x + size * .12f, y + box_h - size * .4f},
                        IM_COL32(59, 138, 55, alpha(255)));
    float line_y = y + pad;
    for (std::size_t i = 0; i < hints.size(); ++i) {
        draw->AddText(font, size, {x + pad, line_y}, IM_COL32(255, 212, 92, alpha(255)),
                      keys[i].c_str(), nullptr, text_w);
        line_y += font->CalcTextSizeA(size, FLT_MAX, text_w, keys[i].c_str()).y;
        draw->AddText(font, size, {x + pad, line_y}, IM_COL32(255, 248, 232, alpha(255)),
                      hints[i].action, nullptr, text_w);
        line_y += font->CalcTextSizeA(size, FLT_MAX, text_w, hints[i].action).y + size * .5f;
    }
}

void Overlay::DrawFps(const PlayerSettings& p, float scale, float k, float width, float height) {
    namespace P = Presentation;
    char label[32];
    std::snprintf(label, sizeof(label), "%.0f FPS", fps);
    const float unit = scale * p.fps_size, size = 20.f * unit;   // (its box and edges follow its size)
    const ImVec2 text = Look::Measure(Face::Game, size, label);
    const ImVec2 pad{6.f * unit, 3.f * unit};
    const float edge = 5.f * scale;   // from the window's edge to the box
    // (a phone's screen has rounded corners: in from its sides)
    const float side = albw_touchpad_here() ? std::max(edge, height * .05f) : edge;
    const bool bottom = p.fps_place >= P::HudBottomLeft;
    const int column = p.fps_place % 3;   // left, middle, right
    ImVec2 pos{column == 0 ? side + pad.x : column == 1 ? (width - text.x) / 2.f : width - side - pad.x - text.x,
               bottom ? height - edge - pad.y - text.y : edge + pad.y};
    if (!bottom && Visible()) pos.y += 52.f * k;   // below the settings' tab bar
    if (p.fps_place == P::HudBottomLeft && hint_started.load() >= 0.0) pos.y -= 64.f * scale;   // above the title's hint (DrawHint)
    auto* draw = ImGui::GetForegroundDrawList();
    if (p.fps_background) {
        draw->AddRectFilled({pos.x - pad.x, pos.y - pad.y}, {pos.x + text.x + pad.x, pos.y + text.y + pad.y},
                            IM_COL32(0, 0, 0, 140), 4.f * unit);
    } else {   // read over snow as over a dark room
        const float o = std::max(1.f, size * .06f);
        for (int i = 0; i < 8; ++i) {
            Look::Text(draw, Face::Game, size, {pos.x + o * std::cos(i * .785f), pos.y + o * std::sin(i * .785f)}, IM_COL32(0, 0, 0, 200), label);
        }
    }
    Look::Text(draw, Face::Game, size, pos, C(M::White), label);
    fps_bottom = p.fps_place == P::HudTopMiddle ? pos.y + text.y + pad.y : 0.f;
}

/// A word over the game's top for a moment, on a gold plate: a state saved or loaded, the screen layout
void Overlay::ShowToast(const std::string& text, double seconds) {
    std::scoped_lock lock{mutex};
    toast = text;
    toast_since = Now();
    toast_until = toast_since + seconds;
}

void Overlay::DrawToast(float k, float width) {
    std::string text;
    double since, until;
    {
        std::scoped_lock lock{mutex};
        text = toast;
        since = toast_since;
        until = toast_until;
    }
    const double now = Now();
    if (text.empty() || now >= until) return;
    const float in = static_cast<float>(std::clamp((now - since) / .10, 0.0, 1.0)), out = static_cast<float>(std::clamp((until - now) / .25, 0.0, 1.0));
    const float alpha = in * out, px = 25.f * k;
    const ImVec2 size = Look::Measure(Face::Game, px, text);
    const float y = std::max(16.f * k, fps_bottom + 10.f * k) - (1.f - in) * 10.f * k, half = size.x * .5f + 20.f * k;
    ImDrawList* const d = ImGui::GetForegroundDrawList();
    Look::Plate(d, {std::floor(width * .5f - half), std::floor(y)}, {std::floor(width * .5f + half), std::floor(y + size.y + 12.f * k)}, 7.f * k, k, alpha);
    Look::TextCentered(d, Face::Game, px, width * .5f, std::floor(y + 6.f * k), C(M::Ink, alpha), text);
}

Overlay& GetOverlay() {
    static Overlay overlay;
    return overlay;
}

} // namespace ALBW
