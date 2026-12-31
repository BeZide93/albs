#pragma once

#include "Actor/Enemy/EnemyParts.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002226D8_10;
struct S_002226D8_18;

// 0x654 bytes, as far as is known
struct S_002226D8_10
{
    u8 unk0[0x5a8];
    EnemyParts unk5A8; // 5A8
};

// 0xb0 bytes, as far as is known
struct S_002226D8_18
{
    u8 unk0[0x80];
    sead::Matrix34f unk80; // 80
};
