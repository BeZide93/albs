#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoMgr;

// Shows or hides a map model at its frame of a cutscene.
// 0x3c bytes, as far as is known
class DemoChangeMapVisibleCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 004B2618 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    sead::FixedSafeString<32> mModelName; // C
    bool mIsVisible; // 38
    u8 unk39[0x3];
};
