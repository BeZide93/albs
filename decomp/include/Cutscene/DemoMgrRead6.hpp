#pragma once

#include "Cutscene/DemoAnimKind.hpp"
#include "Cutscene/DemoAnimList.hpp"
#include "Cutscene/DemoScriptFind.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoAnimSetting;
class DemoScript;
struct S_004B55CC_0;
struct S_004B5D70_23E4;
struct S_004B5D70__2E0;

// What is known while DemoMgr::loadScript reads a cutscene's script: the names so far, every actor's animations and the line's frame.
// 0x19c38 bytes, as far as is known
class DemoScript
{
public:
    s32 findActor(const sead::SafeString& name); // 00691D84

    sead::FixedSafeString<16> mActorNames[16]; // 0
    s32 mActorNum; // 1C0
    sead::FixedSafeString<16> mPropNames[6]; // 1C4
    s32 mPropNum; // 26C
    DemoPaintingNames mPaintingNames; // 270
    DemoAnimList mActorAnims[16]; // 2E4
    DemoAnimList mActorVisibilityAnims[16]; // 5B64
    DemoAnimList mActorMaterialAnims[16]; // B3E4
    DemoAnimList mPropAnims[6]; // 10C64
    DemoAnimList mPropVisibilityAnims[6]; // 12D94
    DemoAnimList mPropMaterialAnims[6]; // 14EC4
    DemoAnimList mPaintingAnims[4]; // 16FF4
    DemoAnimList mPaintingMaterialAnims[4]; // 18614
    s32 mFrame; // 19C34
};

// 0x1c bytes, as far as is known
class DemoAnimSetting
{
public:
    DemoAnimList* mAnims; // 0
    DemoAnimKind mKind; // 4
    DemoAnimKind mNextKind; // 8
    s32 mBlendFrame; // C
    s32 mNextBlendFrame; // 10
    s32 mAnim; // 14
    s32 mNextAnim; // 18
};

// 0x588 bytes, as far as is known
struct S_004B55CC_0
{
    u8 unk0[0x584];
    s32 unk584; // 584
};

// 0x4 bytes, as far as is known
struct S_004B5D70__2E0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004B5D70_23E4
{
    u8 unk0[0x4];
};

bool isDemo10Stage(); // 004B3B10

extern s32 sDemoAnimKindFlags[4];
extern u8 data_006E5F78[];
extern u8 data_006F5B94[];
extern u8 data_006F5BE4[];
extern u8 data_006F6BB8[];
