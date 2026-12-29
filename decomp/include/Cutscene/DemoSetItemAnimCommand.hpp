#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Cutscene/DemoModel.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoSetItemAnimCommand;
struct S_0055DB00;

// 0x14a4 bytes, as far as is known
struct S_0055DB00
{
    u8 unk0[0x1458];
    DemoModel unk1458; // 1458
};

// Plays a prop's animation, and names the one after it, at its frame of a cutscene.
// 0x20 bytes, as far as is known
class DemoSetItemAnimCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055DB00 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mPropIndex; // C
    s32 mAnim; // 10
    s32 mBlendFrame; // 14
    s32 mNextAnim; // 18
    s32 mNextBlendFrame; // 1C
};
