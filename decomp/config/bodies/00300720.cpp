// A number of the C library's own format for the conversion between floats and decimals: 64 binary digits, of which the
// highest is always set.
struct BtodNumber {
    u32 mExponent; // 0  with the sign on top, and below it a bit for zero, infinity and what is no number
    u32 mHigh;     // 4
    u32 mLow;      // 8
};

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern BtodNumber _btod_ediv(const BtodNumber* a, const BtodNumber* b, s32 rounding) __asm__("func_00300720");

// Brings a result to 64 digits. Of the digits behind them, lost holds the first 32 (the lowest is also set if any digit
// after those is). rounding: 0 to the nearest, -1 down, all others up.
static BtodNumber round(u32 sign, s32 exponent, u64 mantissa, u32 lost, s32 rounding)
{
    if (exponent < 0) {                                                     // too small: the digits move down until the exponent is 0
        s32 shift = -exponent;
        bool isInexact = lost != 0;
        if (shift > 64) {
            isInexact = isInexact || mantissa != 0;
            lost = 0;
        } else if (shift == 64) {
            isInexact = isInexact || (u32)mantissa != 0;
            lost = mantissa >> 32;
        } else {
            isInexact = isInexact || (shift > 32 && (u32)mantissa << (64 - shift) != 0);
            lost = shift > 32 ? mantissa >> (shift - 32) : (u32)mantissa << (32 - shift);
        }
        mantissa = shift < 64 ? mantissa >> shift : 0;
        lost |= isInexact;
        exponent = 0;
    }

    bool isRoundedUp = rounding != -1;
    if (rounding == 0) isRoundedUp = lost > 0x80000000 || (lost == 0x80000000 && (mantissa & 1) != 0);
    if (lost != 0 && isRoundedUp) {
        ++mantissa;
        if (mantissa == 0) {
            mantissa = 0x8000000000000000;
            ++exponent;
        }
    }
    BtodNumber result = { exponent | sign, (u32)(mantissa >> 32), (u32)mantissa };
    return result;
}

static bool isNormal(const BtodNumber* number)
{
    return (number->mHigh & 0x80000000) != 0 && (number->mExponent & 0x40000000) == 0;
}

VALUE_IN_REGS BtodNumber _btod_ediv(const BtodNumber* a, const BtodNumber* b, s32 rounding)
{
    if (!isNormal(a) || !isNormal(b)) return *a;

    u64 divisor = (u64)b->mHigh << 32 | b->mLow;
    u64 rest = (u64)a->mHigh << 32 | a->mLow;
    s32 exponent = (a->mExponent & 0xFFFFFF) - (b->mExponent & 0xFFFFFF) + 0x3FFE;
    bool isDigit = rest >= divisor;                                         // the digit in front of the others
    if (isDigit) {
        rest -= divisor;
        ++exponent;
    }

    // Digit by digit: the 64 of the result and one more, which decides about the rounding.
    u64 mantissa = isDigit;
    for (s32 i = isDigit ? 1 : 0; i < 64; ++i) {
        bool carry = (rest >> 63) != 0;
        rest <<= 1;
        isDigit = carry || rest >= divisor;
        if (isDigit) rest -= divisor;
        mantissa = mantissa << 1 | isDigit;
    }
    bool isHalf = (rest >> 63) != 0 || rest << 1 >= divisor;
    bool isExact = rest == 0 || (isHalf && rest << 1 == divisor);
    u32 lost = (isHalf ? 0x80000000 : 0) | !isExact;
    return round((a->mExponent ^ b->mExponent) & 0x80000000, exponent, mantissa, lost, rounding);
}
