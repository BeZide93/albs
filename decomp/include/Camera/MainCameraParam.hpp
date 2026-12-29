#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class MainCamera;
struct S_0051D530_;

// 0x1ac bytes, as far as is known
struct S_0051D530_
{
    u8 unk0[0xe4];
    s32 unkE4; // E4
    s32 unkE8; // E8
    u8 unkEC[0xac];
    s32 unk198; // 198
    s32 unk19C; // 19C
    u8 unk1A0[0x4];
    s32 unk1A4; // 1A4
    s32 unk1A8; // 1A8
};

f32 getViewDistanceSq(MainCamera* camera, sead::Vector3f* position); // 0051D588
