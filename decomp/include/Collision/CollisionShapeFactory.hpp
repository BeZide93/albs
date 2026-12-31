#pragma once

#include "Types.hpp"

class CollisionShape;
struct S_00435714;

// 0x74 bytes, as far as is known
struct S_00435714
{
    s32 unk0; // 0
    u8 unk4[0x54];
    f32 unk58; // 58
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
    f32 unk68; // 68
    s32 unk6C; // 6C
    f32 unk70; // 70
};

CollisionShape* createCollisionShape(s32* kind); // 00435714
