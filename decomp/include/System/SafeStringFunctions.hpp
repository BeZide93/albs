#pragma once

#include "Actor/Item/GetItem.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorBase;
class EnemyMedium;
class GetItemParam;
struct S_0011FBD4;
struct S_00120024;
struct S_003A55E8_30;
struct S_003A55E8_4;
struct S_003A55E8_5C;
struct S_00433B08;
struct S_00434C3C;
struct S_00436824;
struct S_00499548;
struct S_00504BC4_;
struct S_00504BC4_50;

// 0x8 bytes, as far as is known
struct S_0011FBD4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00120024
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// How the model of an item is shown when the player gets it.
// 0xec bytes, as far as is known
class GetItemParam
{
public:
    GetItemParam(); // 003A55E8

    sead::FixedSafeString<32> mModelName; // 0
    sead::FixedSafeString<32> mSkeletalAnimName; // 2C
    sead::FixedSafeString<32> mMaterialAnimNames[2]; // 58
    sead::Vector3f mOffset; // B0
    sead::Vector3f mModelOffset; // BC
    f32 mScale; // C8
    sead::Vector3f mRotation; // CC
    s32 mSkeletalAnimFrame; // D8
    s32 mMaterialAnimFrames[2]; // DC
    u8 unkE4[0x4];
    u8 mDemoKind; // E8
    u8 unkE9[0x3];
};

// 0x20 bytes, as far as is known
struct S_003A55E8_4
{
    u8 unk0; // 0
    u8 unk1[0x1e];
    u8 unk1F; // 1F
};

// 0x20 bytes, as far as is known
struct S_003A55E8_30
{
    u8 unk0; // 0
    u8 unk1[0x1e];
    u8 unk1F; // 1F
};

// 0x20 bytes, as far as is known
struct S_003A55E8_5C
{
    u8 unk0; // 0
    u8 unk1[0x1e];
    u8 unk1F; // 1F
};

// 0x8 bytes, as far as is known
struct S_00433B08
{
    s32 unk0; // 0
    const char* unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00434C3C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00436824
{
    s32 unk0; // 0
    const char* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00504BC4_50
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00504BC4_
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00499548
{
    s32 unk0; // 0
    s32 unk4; // 4
};

void getReactionReleaseName(sead::SafeString* out, s32 index); // 0011FBD4
void makeEatenPlayerMatrix(sead::Matrix34f* out, sead::Matrix34f* bodyMatrix); // 0011FE98
void checkMedium(ActorBase* actor); // 0011FF68
void getEnvironmentName(sead::SafeString* out, s32 environment); // 00120024
void getActorName(sead::SafeString* out, s32 id); // 002E0180
void getReactionWeaponName(sead::SafeString* name, s32 index); // 00433B08
void getReactionGroupName(sead::SafeString* name, s32 index); // 00434C3C
void getActorExtraName(sead::SafeString* name, s32 index); // 00436824
void func_00491180(); // 00491180
void func_00491184(); // 00491184
sead::BufferedSafeString* func_00491188(sead::BufferedSafeString* a0, const sead::SafeString& a1); // 00491188
void func_00491254(); // 00491254
void func_00491258(); // 00491258
void func_0049125C(); // 0049125C
void getGetItemModelName(sead::SafeString* out, GetItem item); // 004B9AF4
void func_00688DDC(sead::BufferedSafeString* a0); // 00688DDC
sead::BufferedSafeString* func_00688E10(sead::BufferedSafeString* a0, const sead::SafeString& a1); // 00688E10
void func_00688EDC(sead::BufferedSafeString* a0); // 00688EDC
void func_00688F10(sead::BufferedSafeString* a0); // 00688F10

extern u8 data_006F7088[];
extern EnemyMedium* sMedium;
extern sead::SafeString sActorNames[640];
extern sead::SafeString sReactionReleaseNames[26];
extern sead::SafeString sSceneEnvNames[64];
extern sead::SafeString sExtraNames[85];
