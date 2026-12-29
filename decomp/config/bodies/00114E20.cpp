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
