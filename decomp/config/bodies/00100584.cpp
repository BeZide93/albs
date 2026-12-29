// A number of the C library's own format for the conversion between floats and decimals: 64 binary digits, of which the
// highest is always set.
struct BtodNumber {
    u32 mExponent; // 0  with the sign on top, and below it a bit for zero, infinity and what is no number
    u32 mHigh;     // 4
    u32 mLow;      // 8
};

struct BtodPower {
    BtodNumber mNumber; // 0
    s32 mRounding;      // C  1 rounded up, -1 rounded down
};

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern BtodNumber _btod_ediv(const BtodNumber* a, const BtodNumber* b, s32 rounding) __asm__("func_00300720");
VALUE_IN_REGS extern BtodNumber _btod_emul(const BtodNumber* a, const BtodNumber* b, s32 rounding) __asm__("func_00300750");
extern BtodNumber _btod_etento(s32 exponent, s32 rounding) __asm__("func_00100584");

// 10 to the power of 1, 2, 4, 8 and 16, which are exact.
static const BtodNumber cSmallPowers[] = {
    { 0x4002, 0xA0000000, 0x00000000 },
    { 0x4005, 0xC8000000, 0x00000000 },
    { 0x400C, 0x9C400000, 0x00000000 },
    { 0x4019, 0xBEBC2000, 0x00000000 },
    { 0x4034, 0x8E1BC9BF, 0x04000000 },
};

// 10 to the power of 55, 110, 220 and 440.
static const BtodPower cLargePowers[] = {
    { { 0x40B5, 0xD0CF4B50, 0xCFE20766 }, 1 },
    { { 0x416C, 0xAA51823E, 0x34A7EEDF }, 1 },
    { { 0x42D9, 0xE2A0B5DC, 0x971F303A }, -1 },
    { { 0x45B4, 0xC8A025FD, 0x4FC1A3E9 }, -1 },
};

BtodNumber _btod_etento(s32 exponent, s32 rounding)
{
    // The exponent is a multiple of 55 and a rest between -27 and 27.
    BtodNumber small = { 0x3FFF, 0x80000000, 0x00000000 };
    BtodNumber large = { 0x3FFF, 0x80000000, 0x00000000 };
    s32 multiple = (exponent + 128 * 55 + 27) / 55 - 128;
    s32 rest = (exponent + 128 * 55 + 27) % 55 - 27;
    bool isDivided = rest < 0;
    if (isDivided) rest = -rest;

    for (s32 i = 0; rest != 0; rest >>= 1, ++i) {
        if (rest & 1) small = _btod_emul(&small, &cSmallPowers[i], rounding);
    }
    for (s32 i = 0; multiple != 0; multiple >>= 1, ++i) {
        if ((multiple & 1) == 0) continue;
        BtodNumber power = cLargePowers[i].mNumber;
        if (cLargePowers[i].mRounding == -rounding) power.mLow += rounding;  // it was rounded the other way
        large = _btod_emul(&large, &power, rounding);
    }
    return isDivided ? _btod_ediv(&large, &small, rounding) : _btod_emul(&large, &small, rounding);
}
