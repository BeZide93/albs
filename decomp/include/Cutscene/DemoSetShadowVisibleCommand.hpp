#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;

// Shows or hides an actor's shadow at its frame of a cutscene.
// 0x14 bytes, as far as is known
class DemoSetShadowVisibleCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 00560624 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mActorIndex; // C
    bool mIsVisible; // 10
    u8 unk11[0x3];
};
