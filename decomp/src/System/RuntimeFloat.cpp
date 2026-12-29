#include "System/RuntimeFloat.hpp"

#include "Effect/Emitter.hpp"
#include "Raw.hpp"
#include "Types.hpp"

u32 __ieee_status(u32 mask, u32 flags)
{
    return 0;
}

// The C library's __aeabi_f2lz: float to 64-bit integer.
s32 func_00114608(s32 a0)
{
    s32 v = (u32)a0 >> 0x16 & 1;
    s32 v2 = a0 << 8;
    if (a0 >> 0x17 != 0) v2 |= (s32)0x80000000;
    if (a0 >> 0x17 >= 0) {
        s32 v5 = 0xBE - (a0 >> 0x17);
        if (0xBE <= (u32)(a0 >> 0x17)) return convertSpecialToS64(a0);
        return (u32)v5 >= 32 ? lsr(v2, v5 - 32) : lsl(v2, 32 - v5);
    }
    if ((u32)a0 > (u32)(s32)(s32)0xDF000000) return convertSpecialToS64(a0);
    s32 v4 = (u8)(a0 >> 0x17);
    if (v4 == 0) v2 &= 0x7FFFFFFF;
    return -((u32)(0xBE - v4) >= 32 ? lsr(v2, 0xBE - v4 - 32) : lsl(v2, 32 - (0xBE - v4)));
}

// The part of __aeabi_f2lz for numbers that are too large.
s64 convertSpecialToS64(s32 raw)
{
    if ((u32)(raw << 1) > 0xFF000000) return 0;                             // not a number
    return saturateToS64(raw);
}

// For numbers that don't fit: the smallest or the largest one that does.
s64 saturateToS64(s32 raw)
{
    s32 v = ~(raw >> 0x1F);
    return join(v, v ^ (s32)0x80000000);
}

// A number of the C library's own format for the conversion between floats and decimals: 64 binary digits, of which the
// highest is always set.
struct BtodNumber {
    u32 mExponent; // 0  with the sign on top, and below it a bit for zero, infinity and what is no number
    u32 mHigh;     // 4
    u32 mLow;      // 8
};

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern BtodNumber _d2e_denorm_low(u32 exponent, u32 high, u32 low) __asm__("func_00114E20");
VALUE_IN_REGS extern BtodNumber _d2e_norm_op1(u32 exponent, u32 high, u32 low) __asm__("func_00114690");

// For zero and for the smallest doubles, which don't have the highest digit that _btod_d2e has put in.
VALUE_IN_REGS BtodNumber _d2e_norm_op1(u32 exponent, u32 high, u32 low)
{
    BtodNumber number = { exponent, high, low };
    if ((high & 0x80000000) == 0) return number;
    high &= 0x7FFFFFFF;
    if (high == 0) return _d2e_denorm_low(exponent, high, low);

    s32 shift = 0;
    for (s32 step = 16; step > 0; step >>= 1) {
        if (high >> (32 - step) != 0) continue;
        high <<= step;
        shift += step;
    }
    number.mExponent = exponent - shift + 1;
    number.mHigh = high | low >> (32 - shift);
    number.mLow = low << shift;
    return number;
}

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern BtodNumber _d2e_denorm_low(u32 exponent, u32 high, u32 low) __asm__("func_00114E20");

// For a double so small that only the lower half has digits.
VALUE_IN_REGS BtodNumber _d2e_denorm_low(u32 exponent, u32 high, u32 low)
{
    s32 shift = 0;
    for (s32 step = 16; step > 0; step >>= 1) {
        if (low >> (32 - step) != 0) continue;
        low <<= step;
        shift += step;
    }
    BtodNumber number = { exponent - 31 - shift, low, 0 };
    return number;
}
