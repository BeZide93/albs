#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// How a try at one of the minigames ended, in large letters.
// 0x74 bytes
class SRCJudge : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(SRCJudge, LayoutWindow);
    SRCJudge(); // 00438700
    void show(s16 kind, s32 position); // 00438580

};
