#pragma once

#include "Actor/AreaLoad.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ContactInfo;
struct S_002D1724_0;
struct S_002D34B4_8;
struct S_002D34B4_8_0;
struct S_002D34B4_8_64;
struct S_002D34B4_8_64_0;
struct S_003402A8_38;
struct S_00340470_84;
struct S_00340470_B0;
struct S_003417D8;
struct S_003418B8;
struct S_003418E0;
struct S_00341C30_1E4;
struct S_00341C30_24;
struct S_00341C30_24_614;
struct S_00342764;
class SafePoint;
class WallContacts;

// 0x4b4 bytes, as far as is known
struct S_002D1724_0
{
    u8 unk0[0x4b0];
    s32 unk4B0; // 4B0
};

// 0x14 bytes, as far as is known
struct S_002D34B4_8_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_002D34B4_8_64
{
    S_002D34B4_8_64_0* unk0; // 0
};

// 0x1f0 bytes, as far as is known
struct S_002D34B4_8
{
    S_002D34B4_8_0* unk0; // 0
    u8 unk4[0x58];
    s32 unk5C; // 5C
    u8 unk60[0x4];
    S_002D34B4_8_64* unk64; // 64
    u8 unk68[0x184];
    s32* unk1EC; // 1EC
};

// 0x108 bytes, as far as is known
struct S_003402A8_38
{
    u8 unk0[0x104];
    f32 unk104; // 104
};

// The walls touched in this frame, each direction and each actor once.
// 0xb8 bytes, as far as is known
class WallContacts
{
public:
    void add(ContactInfo* contact); // 00340470

    sead::Vector3f mNormals[10]; // 0
    bool mIsWall[10]; // 78
    u8 unk82[0x2];
    s32 mNormalNum; // 84
    s32 mActorIds[10]; // 88
    s32 mActorIdNum; // B0
    bool mStopsDash; // B4
    u8 unkB5[0x3];
};

// 0x4 bytes, as far as is known
struct S_00340470_84
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00340470_B0
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_003417D8
{
    u8 unk0[0x10];
    s32 unk10; // 10
    f32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x4];
    u16 unk20; // 20
    u8 unk22[0x6];
    s32 unk28; // 28
};

// 0x22 bytes, as far as is known
struct S_003418B8
{
    u8 unk0[0x20];
    u16 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_00341C30_1E4
{
    u8 unk0[0x4];
};

// 0x618 bytes, as far as is known
struct S_00341C30_24
{
    u8 unk0[0x614];
    S_00341C30_24_614* unk614; // 614
};

// 0x44 bytes, as far as is known
struct S_00341C30_24_614
{
    u8 unk0[0x42];
    s16 unk42; // 42
};

// 0x24 bytes, as far as is known
struct S_00342764
{
    u8 unk0[0x10];
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x4];
    u16 unk20; // 20
    u8 unk22[0x2];
};

// A place where the player stood safely and can be put back to.
// 0x28 bytes, as far as is known
class SafePoint
{
public:
    SafePoint(); // 003441D8

    sead::Vector3f mPosition; // 0
    sead::Vector3f mPrevPosition; // C
    StageLocation mLocation; // 18
    bool mIsInWater; // 24
    u8 unk25[0x3];
};

// 0x8c bytes, as far as is known
struct S_002D34B4_8_64_0
{
    u8 unk0[0x7c];
    s32 unk7C; // 7C
    u8 unk80[0x8];
    u8 unk88; // 88
    u8 unk89[0x3];
};

// 0xc bytes, as far as is known
struct S_003418E0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};
