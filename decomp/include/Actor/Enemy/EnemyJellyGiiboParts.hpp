#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00542868;
struct S_006623B0;

// 0xc bytes, as far as is known
struct S_00542868
{
    sead::Vector3f* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_006623B0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

extern s32 cActorId_EnemyGiibo;
