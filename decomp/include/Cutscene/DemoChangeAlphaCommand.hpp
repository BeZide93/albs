#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoChangeAlphaCommand;
class DemoMgr;
struct S_004F0AD4_8;
struct S_004F0AD4_8_0;
struct S_0055DA24;

// 0x1c bytes, as far as is known
struct S_004F0AD4_8_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x1418 bytes, as far as is known
struct S_0055DA24
{
    u8 unk0[0x1418];
};

// 0x4 bytes, as far as is known
struct S_004F0AD4_8
{
    S_004F0AD4_8_0* unk0; // 0
};

// The command ChangeAlpha of a cutscene: fades an actor in or out.
// 0x1c bytes, as far as is known
class DemoChangeAlphaCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055DA24 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mActorIndex; // C
    f32 mStart; // 10
    f32 mEnd; // 14
    s32 mFrameNum; // 18
};
