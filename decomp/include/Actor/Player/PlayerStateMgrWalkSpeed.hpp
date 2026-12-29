#pragma once

#include "Types.hpp"

struct S_002900EC_14;
struct S_002900EC_48;
struct S_002900EC_48_44;

// 0x28 bytes, as far as is known
struct S_002900EC_14
{
    u8 unk0[0x24];
    f32 unk24; // 24
};

// 0x48 bytes, as far as is known
struct S_002900EC_48
{
    u8 unk0[0x44];
    S_002900EC_48_44* unk44; // 44
};

// 0x4 bytes, as far as is known
struct S_002900EC_48_44
{
    s32 unk0; // 0
};
