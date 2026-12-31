#pragma once

#include "Types.hpp"

class BossCameraDelegate;
class CameraParam;
struct S_0036B868_0;
struct S_0036BA50_C_0;
struct S_0036C0B0_C_0;

// 0xc bytes, as far as is known
struct S_0036B868_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x38 bytes, as far as is known
struct S_0036BA50_C_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_0036C0B0_C_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
class BossCameraDelegate
{
public:
    s32* unk0; // 0
};

extern CameraParam sCameraParams[90];
