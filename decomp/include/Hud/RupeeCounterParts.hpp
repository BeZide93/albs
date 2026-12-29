#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class LiverNumberCounter;
struct S_0036B06C;
struct S_0036B150;

// 0x78 bytes, as far as is known
struct S_0036B06C
{
    u8 unk0[0x50];
    s32 unk50; // 50
    u8 unk54[0x20];
    u8 unk74; // 74
    u8 unk75[0x3];
};

// 0x4 bytes, as far as is known
struct S_0036B150
{
    LiverNumberCounter* unk0; // 0
};

extern sead::SafeString sRupeeNumPaneName;
extern sead::Vector3f sSingleLiverPosition;
