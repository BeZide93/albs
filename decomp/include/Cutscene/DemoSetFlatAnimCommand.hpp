#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoSetFlatAnimCommand;
struct S_0055DA84;

// 0x18a4 bytes, as far as is known
struct S_0055DA84
{
    u8 unk0[0x18a4];
};

// Plays a painting's animation, and names the one after it, at its frame of a cutscene.
// 0x20 bytes, as far as is known
class DemoSetFlatAnimCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055DA84 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mPaintingIndex; // C
    s32 mAnim; // 10
    s32 mBlendFrame; // 14
    s32 mNextAnim; // 18
    s32 mNextBlendFrame; // 1C
};
