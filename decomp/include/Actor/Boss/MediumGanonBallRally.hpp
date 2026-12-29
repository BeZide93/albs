#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerTarget;
struct S_00437950;
struct S_00437950_;

// 0x8 bytes, as far as is known
struct S_00437950
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00437950_
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

void func_00437870(); // 00437870
bool clampToCircle(sead::Vector3f* position, sead::Vector3f* center, f32 radius); // 00437874
void func_004378F8(); // 004378F8
s32 getGanonBallRallyMax(s32 level); // 004378FC
s32 compareTargetDistance(PlayerTarget* a, PlayerTarget* b); // 00437950
