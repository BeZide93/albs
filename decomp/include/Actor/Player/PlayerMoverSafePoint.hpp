#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00340704_24;
struct S_00340704_4C;

// 0x8 bytes, as far as is known
struct S_00340704_4C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x3dc bytes, as far as is known
struct S_00340704_24
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
};
