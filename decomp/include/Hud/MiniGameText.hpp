#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class Pane; } }

// What to do in a minigame, one of five texts.
// 0x88 bytes
class MiniGameText : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(MiniGameText, LayoutWindow);
    MiniGameText(); // 0044F34C
    virtual void updateWait(); // 0044F2B8 v28
    virtual s32 vf4C() { return 0; } // never called: not in the game, v4C
    void show(s32 kind); // 0044F2BC

    nw::lyt::Pane* mTextPanes[5]; // 74
};
