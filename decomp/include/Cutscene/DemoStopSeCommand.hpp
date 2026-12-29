#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoStopSeCommand;
struct S_004A6710_10;
struct S_004A6710_C;
namespace xlink { class UserResourceSLink; }

// 0x10 bytes, as far as is known
struct S_004A6710_C
{
    u8 unk0[0xc];
    xlink::UserResourceSLink* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_004A6710_10
{
    s32* unk0; // 0
};

// Stops one of an actor's sounds at its frame of a cutscene.
// 0x3c bytes, as far as is known
class DemoStopSeCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0054F554 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mActorIndex; // C
    sead::FixedSafeString<32> mName; // 10
};
