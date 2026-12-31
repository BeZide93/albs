#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "System/PackedColor.hpp"
#include "Types.hpp"

class DemoChangeLightParamCommand;
class DemoLightParam;
class DemoMgr;
struct S_00560548;

// 0x18 bytes, as far as is known
class DemoLightParam
{
public:
    PackedColor mDiffuse; // 0
    PackedColor mAmbient; // 4
    PackedColor mSpecular0; // 8
    PackedColor mSpecular1; // C
    f32 mNear; // 10
    f32 mFar; // 14
};

// 0x2400 bytes, as far as is known
struct S_00560548
{
    u8 unk0[0x23fc];
    s32 unk23FC; // 23FC
};

// The command ChangeLightParam of a cutscene: starts to fade a light slot to other colors.
// 0x18 bytes, as far as is known
class DemoChangeLightParamCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 00560548 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mParam; // C
    s32 mSlot; // 10
    s32 mFrameNum; // 14
};

extern u32 sDemoLightParamNums[10];
