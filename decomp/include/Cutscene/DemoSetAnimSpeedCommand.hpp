#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoSetAnimSpeedCommand;
struct S_0055EC48;

// 0x1418 bytes, as far as is known
struct S_0055EC48
{
    u8 unk0[0x1418];
};

// Sets the speed of an actor's animation at its frame of a cutscene.
// 0x14 bytes, as far as is known
class DemoSetAnimSpeedCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055EC48 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mActorIndex; // C
    f32 mSpeed; // 10
};
