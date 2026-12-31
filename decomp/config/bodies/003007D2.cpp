// A number of the C library's own format for the conversion between floats and decimals: 64 binary digits, of which the
// highest is always set.
struct BtodNumber {
    u32 mExponent; // 0  with the sign on top, and below it a bit for zero, infinity and what is no number
    u32 mHigh;     // 4
    u32 mLow;      // 8
};

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern BtodNumber _btod_d2e(u32 high, u32 low) __asm__("func_001138B4");
VALUE_IN_REGS extern BtodNumber _btod_ediv(const BtodNumber* a, const BtodNumber* b, s32 rounding) __asm__("func_00300720");
VALUE_IN_REGS extern BtodNumber _btod_emul(const BtodNumber* a, const BtodNumber* b, s32 rounding) __asm__("func_00300750");
extern BtodNumber _btod_etento(s32 exponent, s32 rounding) __asm__("func_00100584");
extern FpDigits _fp_digits(u8* digits, f64* value, s32 wanted, s32 isFixed) __asm__("func_003007D2");

// The decimal digits of a number, without its sign. wanted says how many, or with isFixed how many behind the point.
FpDigits _fp_digits(u8* digits, f64* value, s32 wanted, s32 isFixed)
{
    const s32 mostDigits = 17;
    // The same in two halves makes 1 of the lowest digit in a number of 64 bits: emul and ediv round it to an integer then.
    const s32 halfOfInteger = (0x3FFF + 63) / 2;

    u32 low = ((const u32*)value)[0];
    u32 high = ((const u32*)value)[1];
    s32 binaryExponent = high << 1 >> 21;
    if (binaryExponent == 0) binaryExponent = -1;

    s32 rounding = __ieee_status(0, 0) >> 22 & 3;                            // 0 to the nearest, 1 up, 2 down, 3 towards 0
    if ((s32)high < 0 && (rounding == 1 || rounding == 2)) rounding = 3 - rounding;
    if (rounding > 1) rounding = -1;

    FpDigits result;
    if ((high << 1 | low) == 0) {
        s32 count = 0;
        s32 exponent = -wanted - 1;
        if (isFixed != 1) {
            for (; count < wanted; ++count) digits[count] = '0';
            count = wanted;
            exponent = 0;
        }
        digits[count] = '\0';
        result.mIsFixed = isFixed;
        result.mExponent = exponent;
        result.mCount = count;
        return result;
    }

    s32 exponent = (binaryExponent - 1023) * 0x4D10 >> 16;                   // times log10(2), which may be one too few
    for (;;) {
        s32 shift = isFixed ? -wanted : exponent - wanted + 1;               // the power of 10 of the last digit
        BtodNumber power = _btod_etento(shift > 0 ? shift : -shift, shift > 0 ? -rounding : rounding);
        BtodNumber number = _btod_d2e(high, low);
        number.mExponent -= halfOfInteger;
        if (shift > 0) {
            power.mExponent += halfOfInteger;
            number = _btod_ediv(&number, &power, rounding);
        } else {
            power.mExponent -= halfOfInteger;
            number = _btod_emul(&number, &power, rounding);
        }
        u64 rest = (u64)number.mHigh << 32 | number.mLow;
        if ((number.mExponent & 0xFFFF) != 0) rest = 0x7FFFFFFFFFFFFFFF;     // too large for 64 bits

        if (!isFixed) {
            for (s32 i = wanted - 1; i >= 0; --i, rest /= 10) digits[i] = '0' + rest % 10;
            if (rest != 0) {
                ++exponent;
            } else if (digits[0] == '0') {
                --exponent;
            } else {
                result.mCount = wanted;
                result.mExponent = exponent;
                break;
            }
        } else {
            s32 count = 0;
            for (; rest != 0 && count < mostDigits; rest /= 10) digits[count++] = '0' + rest % 10;
            if (rest == 0) {
                for (s32 i = 0, j = count - 1; i < j; ++i, --j) {
                    u8 digit = digits[j];
                    digits[j] = digits[i];
                    digits[i] = digit;
                }
                result.mCount = count;
                result.mExponent = count - wanted - 1;
                break;
            }
            wanted = mostDigits;                                             // more than there can be: only the first ones
            isFixed = false;
        }
    }
    digits[result.mCount] = '\0';
    result.mIsFixed = isFixed;
    return result;
}
