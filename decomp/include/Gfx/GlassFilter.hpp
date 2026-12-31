#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class ConstantColorHook;
class GlassFilter;
class ModelResource;
struct S_0016CF38_24;
struct S_0016CF38_24_0;
struct S_0016CF38_4;
struct S_0016CF38_4_DC;
struct S_0016CF38_8;
struct S_0016D47C_0;
struct S_0016D47C_0_20;
struct S_0016D47C_18;
struct S_0016D9C0_8;
struct S_0016D9C0_C;
namespace sead { class Heap; }

// 0x14 bytes, as far as is known
struct S_0016CF38_24_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xe0 bytes, as far as is known
struct S_0016CF38_4
{
    u8 unk0[0xc8];
    s32 unkC8; // C8
    u8 unkCC[0x4];
    s32* unkD0; // D0
    s32 unkD4; // D4
    u8 unkD8[0x4];
    S_0016CF38_4_DC* unkDC; // DC
};

// 0x4 bytes, as far as is known
struct S_0016CF38_4_DC
{
    s32 unk0; // 0
};

// 0xa4 bytes, as far as is known
struct S_0016D47C_0
{
    u8 unk0[0x20];
    S_0016D47C_0_20* unk20; // 20
    u8 unk24[0x50];
    sead::Matrix34f unk74; // 74
};

// 0x4 bytes, as far as is known
struct S_0016D47C_0_20
{
    u16* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0016CF38_24
{
    S_0016CF38_24_0* unk0; // 0
};

// 0x40 bytes, as far as is known
struct S_0016CF38_8
{
    u8 unk0[0x3d];
    u8 unk3D; // 3D
    u8 unk3E[0x2];
};

// 0x4 bytes, as far as is known
struct S_0016D47C_18
{
    u8 unk0[0x4];
};

// 0xc0 bytes, as far as is known
struct S_0016D9C0_8
{
    s32 unk0; // 0
    u8 unk4[0xc];
    s32 unk10; // 10
    s32 unk14; // 14
    S_0016D9C0_8* unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    S_0016D9C0_8* unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    u8 unk34[0x4];
    u8 unk38; // 38
    u8 unk39[0x87];
};

// A pane in front of the camera, for example for mist or a tint.
// 0x38 bytes, as far as is known
class GlassFilter
{
public:
    GlassFilter(); // 0016D9C0
    void load(const sead::SafeString& name, sead::Heap* heap); // 0016CF38
    void calc(); // 0016D47C
    void playMaterialAnim(s32 index); // 0016CEA0

    ActorModel* mModel; // 0
    ModelResource* mResource; // 4
    ConstantColorHook* mColorHook; // 8
    Animator* mAnimator; // C
    u8 mTargetColor[4]; // 10
    u8 mModelColor[4]; // 14
    s32 mFrame; // 18
    s32 mFrameNum; // 1C
    f32 mRate; // 20
    sead::Heap* mHeap; // 24
    sead::Vector3f mLastPosition; // 28
    bool mIsEnabled; // 34
    bool mIsVisible; // 35
    bool mIsScrolling; // 36
    bool mGrowsWithDepth; // 37
};

// 0x8 bytes, as far as is known
struct S_0016D9C0_C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

void placeBeforeCamera(ActorModel* model, f32 distanceRate); // 0016D37C

extern u8 data_006E62C8[];
extern u8 data_006E83AC[];
