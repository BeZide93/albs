#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class RailPoint;
struct S_0032B90C_C60;
struct S_0032BA20_A94_28;
struct S_0032CBB8_D0;
struct S_0032CCC4_AC;

// 0x4 bytes, as far as is known
struct S_0032B90C_C60
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0032CBB8_D0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0032BA20_A94_28
{
    RailPoint* unk0; // 0
};

// 0x168 bytes, as far as is known
struct S_0032CCC4_AC
{
    u8 unk0[0x30];
    u8 unk30; // 30
    u8 unk31[0x4f];
    sead::Matrix34f unk80; // 80
    u8 unkB0[0xb4];
    s32 unk164; // 164
};

extern sead::Vector3f sBlackShueyesRecoverCameraOffset;
