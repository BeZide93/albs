#pragma once

#include "Gfx/Color4u8.hpp"
#include "Types.hpp"

class DemoLightFade;
class DemoLightParam;
struct S_004F1D20_1A4;
struct S_004F1D20_34;

// 0x4 bytes, as far as is known
struct S_004F1D20_34
{
    u8 unk0[0x4];
};

// Changes the colors and the reach of one light during a cutscene.
// 0x40 bytes, as far as is known
class DemoLightFade
{
public:
    DemoLightFade(); // 004F1FB4
    void update(s32 slot); // 004F1D20
    static void start(DemoLightFade* fades, DemoLightParam* param, s32 slot, s32 frameNum); // 004F19B0
    static void updateAll(DemoLightFade* fades); // 004F2084

    sead::Color4u8 mStartDiffuse; // 0
    sead::Color4u8 mStartAmbient; // 4
    sead::Color4u8 mStartSpecular0; // 8
    sead::Color4u8 mStartSpecular1; // C
    f32 mStartNear; // 10
    f32 mStartFar; // 14
    sead::Color4u8 mEndDiffuse; // 18
    sead::Color4u8 mEndAmbient; // 1C
    sead::Color4u8 mEndSpecular0; // 20
    sead::Color4u8 mEndSpecular1; // 24
    f32 mEndNear; // 28
    f32 mEndFar; // 2C
    s32 mFrameNum; // 30
    s32 mFrame; // 34
    bool mIsActive; // 38
    bool mHasDiffuse; // 39
    bool mHasAmbient; // 3A
    bool mHasSpecular0; // 3B
    bool mHasSpecular1; // 3C
    bool mHasRange; // 3D
    u8 unk3E[0x2];
};

// 0x4 bytes, as far as is known
struct S_004F1D20_1A4
{
    u8 unk0[0x4];
};
