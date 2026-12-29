#pragma once

#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_006CE070_0;
struct S_C_006CE070_14;
struct S_C_006CE070_14_0;
struct S_C_006CE070_30;

// 0x1e0c bytes, as far as is known
struct S_C_006CE070_0
{
    s32 unk0; // 0
    u8 unk4[0x24];
    s32 unk28; // 28
    u8 unk2C[0x1d84];
    s32 unk1DB0; // 1DB0
    u8 unk1DB4[0x4c];
    sead::BufferedSafeString unk1E00; // 1E00
};

// 0x8c bytes, as far as is known
struct S_C_006CE070_14
{
    S_C_006CE070_14_0* unk0; // 0
    SEPlayer unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_006CE070_30
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
struct S_C_006CE070_14_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};
