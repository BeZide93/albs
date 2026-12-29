#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class RailPoint;
struct S_003292DC_510;
struct S_003292DC_A88;
struct S_003299A4_A98_28;
struct S_00329C70_A94_28;
struct S_00329FB4_510;

// 0x78 bytes, as far as is known
struct S_003292DC_A88
{
    u8 unk0[0x74];
    f32 unk74; // 74
};

// 0x5 bytes, as far as is known
struct S_003292DC_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0x5 bytes, as far as is known
struct S_00329FB4_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0x24 bytes, as far as is known
struct S_003299A4_A98_28
{
    S_003299A4_A98_28* unk0; // 0
    u8 unk4[0x14];
    sead::Vector3f unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_00329C70_A94_28
{
    RailPoint* unk0; // 0
};

extern s32 sBlackShueyesMinPointAngle;
extern s32 sBlackShueyesRingSpeedFast;
