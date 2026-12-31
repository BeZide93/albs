#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001E4BE4;

// 0xc bytes, as far as is known
struct S_001E4BE4
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

bool isInSwordReach(s32 swordKind, sead::Vector3f* position); // 001E4BE4
