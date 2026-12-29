#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoSetScaleCommand;
struct S_00558600;

// 0x1418 bytes, as far as is known
struct S_00558600
{
    u8 unk0[0x1418];
};

// Changes the size of an actor at its frame of a cutscene.
// 0x14 bytes, as far as is known
class DemoSetScaleCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 00558600 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mActorIndex; // C
    f32 mScale; // 10
};
