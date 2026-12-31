#pragma once

#include "Math/Vector.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

class NpcTurtleMother;
struct S_0051CE88;

// 0x4 bytes, as far as is known
struct S_0051CE88
{
    s32 unk0; // 0
};

bool findTurtleMother(NpcTurtleMother** mother); // 0051CE88
f32 stepEaseOut(f32* progress, f32 from, f32 to, f32 step); // 0051CF68
void copyXZ(sead::Vector3f* out, sead::Vector3f* in); // 0051D020
f32 getRandomAverage(sead::Random* random, f32 range); // 0051D034
void lerpAngle(s32* out, s32 from, s32 to, f32 rate); // 0051D0B0
void snapAngle(s32* angle, s32 stepNum); // 0051D134
