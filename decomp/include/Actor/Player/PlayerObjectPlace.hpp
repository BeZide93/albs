#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001DBDDC_5F4;
struct S_001DBDDC_5FC;

// 0x3b4c bytes, as far as is known
struct S_001DBDDC_5F4
{
    u8 unk0[0x3b40];
    sead::Vector3f unk3B40; // 3B40
};

// 0x28 bytes, as far as is known
struct S_001DBDDC_5FC
{
    u8 unk0[0x24];
    s32 unk24; // 24
};
