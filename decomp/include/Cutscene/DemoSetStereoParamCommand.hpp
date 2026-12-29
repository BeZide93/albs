#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoSetStereoParamCommand;
struct S_0055FB94;

// 0x2194 bytes, as far as is known
struct S_0055FB94
{
    u8 unk0[0x2188];
    f32 unk2188; // 2188
    f32 unk218C; // 218C
    s32 unk2190; // 2190
};

// Sets the camera animation's depth effect at its frame of a cutscene.
// 0x18 bytes, as far as is known
class DemoSetStereoParamCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055FB94 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    f32 mLevelDistance; // C
    f32 mFactor; // 10
    bool mIsReal; // 14
    u8 unk15[0x3];
};
