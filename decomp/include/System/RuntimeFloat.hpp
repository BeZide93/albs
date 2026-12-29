#pragma once

#include "Types.hpp"

struct S_00114D80;

// 0x4 bytes, as far as is known
struct S_00114D80
{
    s32 unk0; // 0
};

u32 __ieee_status(u32 mask, u32 flags); // 00114600
s32 func_00114608(s32 a0); // 00114608
s64 convertSpecialToS64(s32 raw); // 0011466C
s64 saturateToS64(s32 raw); // 00114684
s32 _d2e_norm_op1(s32 exponent, s32 high, s32 low); // 00114690
s32 _d2e_denorm_low(s32 exponent, s32 high, s32 low); // 00114E20
