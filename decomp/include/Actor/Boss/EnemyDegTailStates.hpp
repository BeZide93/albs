#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyDegTailTrailPoint;
struct S_0019EBFC_11D4;
struct S_0019EBFC_11EC;
struct S_0019EBFC_3A0;
struct S_0019EBFC_410;
struct S_0019EBFC_410_14;
struct S_0019EBFC_420;
struct S_0019ECF8_5A8;

// Where the head was at an earlier moment.
// 0x10 bytes, as far as is known
class EnemyDegTailTrailPoint
{
public:
    EnemyDegTailTrailPoint(); // 0019EBF0

    sead::Vector3f mPosition; // 0
    s32 mAngle; // C
};

// 0x18 bytes, as far as is known
struct S_0019EBFC_410
{
    u8 unk0[0x14];
    S_0019EBFC_410_14* unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_0019EBFC_410_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    u8 unk14[0x12];
    u8 unk26; // 26
    u8 unk27[0x1];
};

// 0x4 bytes, as far as is known
struct S_0019EBFC_3A0
{
    u8 unk0[0x2];
    s16 unk2; // 2
};

// 0x32 bytes, as far as is known
struct S_0019EBFC_420
{
    u8 unk0[0x30];
    u16 unk30; // 30
};

// 0x4 bytes, as far as is known
struct S_0019EBFC_11D4
{
    u8 unk0[0x4];
};

// 0x168 bytes, as far as is known
struct S_0019ECF8_5A8
{
    u8 unk0[0x164];
    s32 unk164; // 164
};

// 0x4 bytes, as far as is known
struct S_0019EBFC_11EC
{
    u8 unk0[0x4];
};

extern sead::Vector3f sEnemyDegTailEventOffset;
