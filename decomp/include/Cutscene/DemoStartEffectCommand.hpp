#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoStartEffectCommand;
struct S_0055DB98;

// 0x1418 bytes, as far as is known
struct S_0055DB98
{
    u8 unk0[0x1418];
};

// Starts an effect of an actor at its frame of a cutscene.
// 0x3c bytes, as far as is known
class DemoStartEffectCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055DB98 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mActorIndex; // C
    sead::FixedSafeString<32> mName; // 10
};
