#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001E1040;
struct S_001E1040_0;

// 0x2c bytes, as far as is known
struct S_001E1040_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_001E1040
{
    S_001E1040_0* unk0; // 0
};

extern s32 sGetItemWobbleStep;
extern sead::Vector3f sGetItemEffectOffset;
