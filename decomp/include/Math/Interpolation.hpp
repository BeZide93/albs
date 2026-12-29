#pragma once

#include "Types.hpp"

struct S_0068C690;

// 0xc bytes, as far as is known
struct S_0068C690
{
    f32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

f32 hermite(f32 t, f32 startTime, f32 startValue, f32 startSlope, f32 endTime, f32 endValue, f32 endSlope); // 0068C7E0
