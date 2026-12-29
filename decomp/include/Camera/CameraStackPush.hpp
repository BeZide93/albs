#pragma once

#include "Types.hpp"

struct S_001E804C_;
struct S_001E804C_10;
struct S_001E804C_E30;
struct S_001E804C_E34;
struct S_001E804C_E34_0;
struct S_001E804C_EB4;
struct S_001E804C_EF4;
class StereoCameraParam;

// 0x4 bytes, as far as is known
struct S_001E804C_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E804C_10
{
    u8 unk0[0x4];
};

// 0x28 bytes, as far as is known
struct S_001E804C_E34_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0xc bytes, as far as is known
class StereoCameraParam
{
public:
    void copyFrom(StereoCameraParam* other); // 0058FBCC

    f32 mLevelDistance; // 0
    f32 mFactor; // 4
    bool mIsReal; // 8
    u8 unk9[0x3];
};

// 0x4 bytes, as far as is known
struct S_001E804C_EB4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E804C_EF4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E804C_E30
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E804C_E34
{
    S_001E804C_E34_0* unk0; // 0
};
