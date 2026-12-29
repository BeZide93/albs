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
