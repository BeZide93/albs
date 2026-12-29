#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_004D8548;
struct S_004D8548_;
struct S_004D8548__;

// 0xc bytes, as far as is known
struct S_004D8548_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4010 bytes, as far as is known
struct S_004D8548
{
    sead::Vector3f unk0; // 0
    sead::Vector3f unkC; // C
    S_004D8548_ unk18; // 18
    s32 unk24; // 24
    sead::Vector3f unk28; // 28
    sead::Vector3f unk34; // 34
    u8 unk40[0x3fd0];
};

// 0xc bytes, as far as is known
struct S_004D8548__
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

void interpolateHermite(sead::Vector3f* out, sead::Vector3f* start, sead::Vector3f* end, f32 time, f32 startTime, f32 startSlope, f32 endTime, f32 endSlope); // 004D8548
