#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Cutscene/DemoLightFade.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Types.hpp"

class DemoChangeGAParamCommand;
class DemoLightFades;
class DemoMgr;
struct S_0055F2C0;

// The fades of a cutscene's lights: those of the six light slots and that of the light on the actors.
// 0x1ac bytes, as far as is known
class DemoLightFades
{
public:
    void startActorLight(sead::Color4f* color, s32 frameNum); // 004F1C4C

    DemoLightFade mFades[6]; // 0
    sead::Color4f mActorLightStart; // 180
    sead::Color4f mActorLightEnd; // 190
    s32 mActorLightFrameNum; // 1A0
    s32 mActorLightFrame; // 1A4
    bool mIsActorLightFading; // 1A8
    u8 unk1A9[0x3];
};

// 0x2400 bytes, as far as is known
struct S_0055F2C0
{
    u8 unk0[0x2204];
    DemoLightFades unk2204; // 2204
    u8 unk23B0[0x4c];
    s32 unk23FC; // 23FC
};

// The command ChangeGAParam of a cutscene: starts to fade the light on the actors to another color.
// 0x14 bytes, as far as is known
class DemoChangeGAParamCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055F2C0 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mParam; // C
    s32 mFrameNum; // 10
};

extern u32 sDemoActorLightNums[10];
