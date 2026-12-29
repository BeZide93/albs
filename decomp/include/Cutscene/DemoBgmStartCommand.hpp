#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoMgr;

// The command BgmStart of a cutscene.
// 0x3c bytes, as far as is known
class DemoBgmStartCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 00558518 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    sead::FixedSafeString<32> mName; // C
    s32 mFadeOutFrames; // 38
};
