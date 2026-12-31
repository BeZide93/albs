#pragma once

#include "Types.hpp"

struct S_0010E0E0_0;
struct S_0010E1C8_0;
struct S_0010E1C8_1C;
struct S_0010E1C8_20;
namespace nn { namespace os { class Thread; } }

// 0x1c bytes, as far as is known
struct S_0010E1C8_20
{
    s32 unk0; // 0
    u8 unk4[0x14];
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
struct S_0010E0E0_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_0010E1C8_1C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0010E1C8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

extern s32 sCurrentThreadHandle;
extern u8 data_006F4F04[];
extern nn::os::Thread sMainThread;
