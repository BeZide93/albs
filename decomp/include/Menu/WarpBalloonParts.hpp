#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0047D480_1C;
struct S_0047D480_1C_0;
struct S_0047D480_1C_0_10;
struct S_0047D480_68;

// 0x4 bytes, as far as is known
struct S_0047D480_1C
{
    S_0047D480_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_0047D480_1C_0
{
    u8 unk0[0x10];
    S_0047D480_1C_0_10* unk10; // 10
};

// 0x48 bytes, as far as is known
struct S_0047D480_1C_0_10
{
    u8 unk0[0x1c];
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    u8 unk28[0x1c];
    u8 unk44; // 44
    u8 unk45[0x3];
};

// 0x48 bytes, as far as is known
struct S_0047D480_68
{
    u8 unk0[0x3c];
    f32 unk3C; // 3C
    u8 unk40[0x4];
    u8 unk44; // 44
    u8 unk45[0x3];
};

extern sead::SafeString sWarpBalloonLayoutName;
extern sead::SafeString sWarpBalloonTextPaneName;
