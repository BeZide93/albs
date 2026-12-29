#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoSetFlatMoveSpeedCommand;
struct S_005605CC;

// 0x18a4 bytes, as far as is known
struct S_005605CC
{
    u8 unk0[0x18a4];
};

// Sets how fast a painting moves at its frame of a cutscene.
// 0x14 bytes, as far as is known
class DemoSetFlatMoveSpeedCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 005605CC v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mPaintingIndex; // C
    f32 mSpeed; // 10
};
