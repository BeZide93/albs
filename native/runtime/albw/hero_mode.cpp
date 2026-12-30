// Hero Mode from the start (#56): a new file's choice between Normal and Hero, before the game was beaten.
//
// The game has all of it: the file select asks which (FileSelectB's ModeSelect state) when a new file is chosen and the save
// says that Hero Mode is unlocked, which the staff credits' record does. Three functions read that flag on the way (decomp/src:
// Menu/FileSelectBCopy.cpp, Menu/FileSelectBSelected.cpp, Save/SaveFilePlayer.cpp). While one of them runs it says yes; the
// save keeps its own, so the credits still tell of Hero Mode the first time, and with the setting off again nothing is left of
// it but the files made with it.
#include <atomic>
#include <cstdint>
#include <cstdio>
extern "C" {
#include "../cpu.h"
#include "../kernel.h"
}
#include "../release.h"
#include "../runtime.h"
#include "albw/presentation.h"

namespace {
constexpr GameAddr kAnimToSelected{0x00459AF0u};   // FileSelectB::executeAnimToSelected: Normal or Hero asked, or the name at once
constexpr GameAddr kHeadLine{0x0045AB40u};         // FileSelectB::enterAnimToSelected: the line above the files
constexpr GameAddr kSetHardMode{0x00320D50u};      // SaveFilePlayer::setHardMode: only while unlocked
constexpr GameAddr kSaveMgr{0x00711DE8u};
constexpr uint32_t kUnlocked = 0x9CC + 0x4214;     // SaveMgr: mSaveData.mIsHardModeUnlocked

thread_local bool inside;
void Hook(CPU* c) {
    if (inside || !ALBW::Presentation::hero_mode.load(std::memory_order_relaxed)) return;
    const uint32_t save = rd32(kSaveMgr);
    if (save < 0x00100000u || !k_region_state(save + kUnlocked) || rd8(save + kUnlocked)) return;
    inside = true;
    wr8(save + kUnlocked, 1);
    CPU k = *c;
    k.r[13] = (c->r[13] - 0x200u) & ~7u;
    k.r[14] = EXIT_MAGIC;
    rt_run(&k);
    wr8(save + kUnlocked, 0);
    inside = false;
    c->r[0] = k.r[0]; c->r[1] = k.r[1];
    c->r[15] = c->r[14];
}
}  // namespace

extern "C" void albw_hero_mode_install(void) {
    for (const GameAddr& at : {kAnimToSelected, kHeadLine, kSetHardMode})
        if (!kSaveMgr || !at || !rt_has_code(at) || !rt_add_call_hook(at, Hook)) {
            std::fprintf(stderr, "albw: the file select is not where this game has it: Hero Mode once the game was beaten only\n");
            return;
        }
}
