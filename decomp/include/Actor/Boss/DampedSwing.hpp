#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DampedSwing;
class EnemyJewelRockPart;
struct S_00222A80_10;
struct S_00222A80_10_40C;
struct S_00222A80_10_510;
struct S_00222A80_18;
struct S_00268110_8F0;
struct S_00268110_8F0_20;
struct S_00268110_8F0_20_14;
struct S_00269938_40C;
struct S_00269938_40C_24;

// 0x514 bytes, as far as is known
struct S_00222A80_10
{
    u8 unk0[0x40c];
    S_00222A80_10_40C* unk40C; // 40C
    u8 unk410[0x100];
    S_00222A80_10_510* unk510; // 510
};

// 0x3a bytes, as far as is known
struct S_00222A80_10_510
{
    u8 unk0[0x38];
    u16 unk38; // 38
};

// 0x24 bytes, as far as is known
struct S_00268110_8F0
{
    u8 unk0[0x20];
    S_00268110_8F0_20* unk20; // 20
};

// 0x18 bytes, as far as is known
struct S_00268110_8F0_20
{
    u8 unk0[0x14];
    S_00268110_8F0_20_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_00268110_8F0_20_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x28 bytes, as far as is known
struct S_00269938_40C
{
    u8 unk0[0x24];
    S_00269938_40C_24* unk24; // 24
};

// 0x10 bytes, as far as is known
struct S_00269938_40C_24
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// An angle that swings from one side to the other, a little less far each time.
// 0x24 bytes, as far as is known
class DampedSwing
{
public:
    DampedSwing(); // 003C3390

    s32 mAngle; // 0
    s32 mTarget; // 4
    s32 mAmplitude; // 8
    s32 mMinStep; // C
    s32 mMaxStep; // 10
    s32 mStopAmplitude; // 14
    f32 mRate; // 18
    f32 mDamping; // 1C
    bool mIsOn; // 20
    u8 unk21[0x3];
};

// 0x14 bytes, as far as is known
class EnemyJewelRockPart
{
public:
    EnemyJewelRockPart(); // 0026779C

    sead::Vector3f mOffset; // 0
    s32 mJoint; // C
    s32 mLife; // 10
};

// 0x80 bytes, as far as is known
struct S_00222A80_10_40C
{
    u8 unk0[0x74];
    s32 unk74; // 74
    s32 unk78; // 78
    s32 unk7C; // 7C
};

// 0xb0 bytes, as far as is known
struct S_00222A80_18
{
    u8 unk0[0x80];
    sead::Matrix34f unk80; // 80
};

void loadSquareRoute(sead::Vector3f* points, s32 rail); // 00330238
bool isAnyCandleBurning(); // 0035AD7C

extern s32 cActorId_ObjRupee;
extern s32 sEnemyJewelRockBiteMaxAngle;
extern bool sIsCandleBurning;
extern sead::SafeString sEnemyJewelRockMaskJointNames[2];
extern sead::SafeString sEnemyJewelRockLimbMeshNames[4];
extern sead::SafeString sEnemyJewelRockPartJointNames[5];
extern sead::SafeString sEnemyJewelRockLimbBreakEffectNames[4];
extern sead::SafeString sEnemyJewelRockLimbBreakNEffectNames[4];
extern sead::SafeString sEnemyJewelRockDarkEffectNames[4];
extern sead::SafeString sEnemyJewelRockHeadJointNames[2];
extern sead::Vector3f sEnemyJewelRockFrontSize;
extern sead::Vector3f sEnemyJewelRockHipSize;
extern sead::Vector3f sEnemyJewelRockBareFrontSize;
extern sead::Vector3f sEnemyJewelRockBareHipSize;
extern sead::Vector3f sEnemyJewelRockFrontSphereOffset;
extern sead::Vector3f sEnemyJewelRockHipSphereOffset;
extern sead::Vector3f sEnemyJewelRockBareFrontSphereOffset;
extern sead::Vector3f sEnemyJewelRockBareHipSphereOffset;
