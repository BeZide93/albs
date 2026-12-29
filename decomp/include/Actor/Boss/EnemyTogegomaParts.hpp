#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
class HitInfo;
struct S_00224068_68C;
struct S_00224068_68C_14;
struct S_002246EC;
struct S_002252F8_598;
struct S_00225324_608;
struct S_00225D18_68C;
struct S_00225D18_68C_14;
struct S_00226A6C_68C;
struct S_00226A6C_68C_14;
struct S_00228AE4_68C;
struct S_00228AE4_68C_14;
struct S_00228B50_68C;
struct S_00228B50_68C_14;
struct S_00228BBC_40C;
struct S_00228BBC_608;

// 0x28 bytes, as far as is known
struct S_00224068_68C_14
{
    u8 unk0[0x14];
    f32 unk14; // 14
    u8 unk18[0xd];
    u8 unk25; // 25
    u8 unk26; // 26
    u8 unk27[0x1];
};

// 0x64 bytes, as far as is known
struct S_002252F8_598
{
    u8 unk0[0x58];
    f32 unk58; // 58
    u8 unk5C[0x4];
    f32 unk60; // 60
};

// 0x10 bytes, as far as is known
struct S_00225324_608
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
};

// 0x28 bytes, as far as is known
struct S_00225D18_68C_14
{
    u8 unk0[0x14];
    f32 unk14; // 14
    u8 unk18[0xd];
    u8 unk25; // 25
    u8 unk26; // 26
    u8 unk27[0x1];
};

// 0x18 bytes, as far as is known
struct S_00226A6C_68C
{
    u8 unk0[0x14];
    S_00226A6C_68C_14* unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_00228AE4_68C
{
    u8 unk0[0x14];
    S_00228AE4_68C_14* unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_00228B50_68C
{
    u8 unk0[0x14];
    S_00228B50_68C_14* unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_00228BBC_608
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002246EC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x18 bytes, as far as is known
struct S_00224068_68C
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x4];
    S_00224068_68C_14* unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_00225D18_68C
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x4];
    S_00225D18_68C_14* unk14; // 14
};

// 0x20 bytes, as far as is known
struct S_00226A6C_68C_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x3];
};

// 0x20 bytes, as far as is known
struct S_00228AE4_68C_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x3];
};

// 0x20 bytes, as far as is known
struct S_00228B50_68C_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x3];
};

// 0x40 bytes, as far as is known
struct S_00228BBC_40C
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x1c];
    s32 unk3C; // 3C
};

void playDamageEffects(sead::Vector3f* position, Actor* actor, HitInfo* hit); // 002B1760
s32 playReflectSound(s32 attackKind, Actor* actor, s32 isThrown); // 004F9874
f32 getHitEffectHeight(); // 004FBF4C

extern sead::SafeString sEnemyTogegomaMaterialAnimNames[1];
extern sead::Vector3f sTogegomaShadowScale;
extern sead::Vector3f sTogegomaOpeningCameraOffset;
extern sead::Vector3f sTogegomaTransformCameraOffset1;
extern sead::Vector3f sTogegomaTransformCameraOffset2;
extern sead::Vector3f sTogegomaDieCameraOffset;
extern sead::SafeString sEnemyTogegomaAnimNames[20];
extern sead::SafeString sEnemyTogegomaEyeAnimNames[2];
