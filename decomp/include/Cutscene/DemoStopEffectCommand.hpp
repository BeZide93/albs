#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoMgr;

// Lets one of an actor's effects fade at its frame of a cutscene.
// 0x3c bytes, as far as is known
class DemoStopEffectCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 004B071C v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mActorIndex; // C
    sead::FixedSafeString<32> mName; // 10
};
