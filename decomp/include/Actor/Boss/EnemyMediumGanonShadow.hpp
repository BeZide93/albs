#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyMediumGanonShadow;
struct S_C_006DE148_1258;
struct S_C_006DE148_1264;
struct S_C_006DE148_5A8;
struct S_C_006DE148_8C8;
struct S_C_006DE148_B0C;
struct S_C_006DE148_B18;
struct S_C_006DE148_B24;
struct S_C_006DE148_B30;
struct S_C_006DE148_B3C;
struct S_C_006DE148_B54;
struct S_C_006DE148_B6C;
struct S_C_006DE148_B9C;
struct S_C_006DE148_C28;
struct S_C_006DE148_C40;
struct S_C_006DE148_C74;
struct S_C_006DE148_D30;
struct S_C_006DE148_D54;
struct S_C_006DE148_D64;
struct S_C_006DE148_D70;
class Shadow;

// 0x4 bytes, as far as is known
struct S_C_006DE148_8C8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_D70
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_C28
{
    u8 unk0[0x4];
};

// 0x28 bytes, as far as is known
struct S_C_006DE148_B0C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    u8 unkC[0x1c];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_1258
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_B9C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_B6C
{
    u8 unk0[0x4];
};

// 0x168 bytes, as far as is known
struct S_C_006DE148_5A8
{
    u8 unk0[0x164];
    s32 unk164; // 164
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_1264
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_D30
{
    EnemyMediumGanonShadow* unk0; // 0
};

// A shadow under one joint of the model.
// 0x2c bytes, as far as is known
class EnemyMediumGanonShadow
{
public:
    Shadow* mShadow; // 0
    s32 mJoint; // 4
    sead::Vector3f mOffset; // 8
    sead::Vector3f mDirection; // 14
    sead::Vector3f mScale; // 20
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_D54
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_D64
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_C_006DE148_B24
{
    u8 unk0[0x10];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_B54
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_B18
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_C40
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_B30
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_B3C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE148_C74
{
    u8 unk0[0x4];
};
