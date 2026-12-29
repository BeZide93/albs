#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoStartFadeCommand;
struct S_0055A288;
namespace sead { class Color4f; }

// 0x2428 bytes, as far as is known
struct S_0055A288
{
    u8 unk0[0x2404];
    s32 unk2404; // 2404
    s32 unk2408; // 2408
    s32 unk240C; // 240C
    s32 unk2410; // 2410
    u8 unk2414; // 2414
    u8 unk2415[0x3];
    f32 unk2418; // 2418
    f32 unk241C; // 241C
    f32 unk2420; // 2420
    f32 unk2424; // 2424
};

// Covers the screen with black or white for a while, from its frame of a cutscene on.
// 0x1c bytes, as far as is known
class DemoStartFadeCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055A288 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mFadeInFrames; // C
    s32 mHoldFrames; // 10
    s32 mFadeOutFrames; // 14
    bool mIsBlack; // 18
    u8 unk19[0x3];
};

extern sead::Color4f sBlack;
