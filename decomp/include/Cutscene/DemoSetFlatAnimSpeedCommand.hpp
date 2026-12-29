#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoSetFlatAnimSpeedCommand;
struct S_005605A0;

// 0x18a4 bytes, as far as is known
struct S_005605A0
{
    u8 unk0[0x18a4];
};

// Sets the speed of a painting's animation at its frame of a cutscene.
// 0x14 bytes, as far as is known
class DemoSetFlatAnimSpeedCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 005605A0 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mPaintingIndex; // C
    f32 mSpeed; // 10
};
