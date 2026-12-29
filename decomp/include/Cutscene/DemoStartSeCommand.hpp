#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoMgr;

// Starts a sound of an actor at its frame of a cutscene.
// 0x3c bytes, as far as is known
class DemoStartSeCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 00555008 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mActorIndex; // C
    sead::FixedSafeString<32> mName; // 10
};
