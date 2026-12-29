#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class NumberCounter;
struct S_0026045C_0;
struct S_00369E80_44;
struct S_00369ED0_44;

// 0x14 bytes, as far as is known
struct S_0026045C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00369ED0_44
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00369E80_44
{
    NumberCounter* unk0; // 0
};

extern s32 sZeroVector3Guard;
extern sead::Vector3f sZeroVector3;
