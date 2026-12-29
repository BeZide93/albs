#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;

// Plays an actor's animation, and names the one after it, at its frame of a cutscene.
// 0x20 bytes, as far as is known
class DemoSetAnimCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 00554F70 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mActorIndex; // C
    s32 mAnim; // 10
    s32 mBlendFrame; // 14
    s32 mNextAnim; // 18
    s32 mNextBlendFrame; // 1C
};
