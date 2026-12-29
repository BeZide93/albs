// A number of the C library's own format for the conversion between floats and decimals: 64 binary digits, of which the
// highest is always set.
struct BtodNumber {
    u32 mExponent; // 0  with the sign on top, and below it a bit for zero, infinity and what is no number
    u32 mHigh;     // 4
    u32 mLow;      // 8
};

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern BtodNumber _d2e_norm_op1(u32 exponent, u32 high, u32 low) __asm__("func_00114690");
VALUE_IN_REGS extern BtodNumber _btod_d2e(u32 high, u32 low) __asm__("func_001138B4");

VALUE_IN_REGS BtodNumber _btod_d2e(u32 high, u32 low)
{
    u32 exponent = high >> 20 & 0x7FF;
    BtodNumber number = { (high & 0x80000000) | exponent, high << 11 | low >> 21, low << 11 };
    if ((high << 1 | low) != 0) {
        number.mExponent += 0x3FFF - 0x3FF;
        number.mHigh |= 0x80000000;                                          // the highest digit, which a double leaves out
    }
    if (exponent == 0) return _d2e_norm_op1(number.mExponent, number.mHigh, number.mLow);
    if (exponent == 0x7FF) number.mExponent |= 0x40000000;
    return number;
}
