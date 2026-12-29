#pragma once

#include "Types.hpp"

class CameraView;
struct S_0015212C_10;
struct S_0015212C_92C;
struct S_0015212C_DF0;
struct S_0015212C_DF0_0;
struct S_0015212C_DF4_0;

// 0x2c bytes, as far as is known
struct S_0015212C_DF0_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x18 bytes, as far as is known
struct S_0015212C_DF4_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_0015212C_DF0
{
    S_0015212C_DF0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0015212C_92C
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_0015212C_10
{
    u8 unk0[0x10];
    S_0015212C_10* unk10; // 10
};

CameraView* constructCameraView(CameraView* view); // 001520B0
