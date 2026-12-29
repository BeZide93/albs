extern void __set_errno(s32);
extern const f32 data_006C385C[];
extern const f32 data_006C386C[];
extern const f32 data_006C387C[];

// A result too large for a float. The sum is made at run time, because it depends on how the processor rounds.
static f32 overflowF()
{
    volatile f32 huge = 1.5845633e29f;
    return huge * huge;
}

f32 expF(f32 x)
{
    s32 raw = bits(x);
    u32 size = raw << 1;                                                    // without the sign
    bool isExtreme = false;
    if (size < 0x67000000 || size > 0x85500000) {
        if (size >= 0xFF000000) return raw == (s32)0xFF800000 ? 0.0f : x + x;
        if (size < 0x67000000) return 1.0f;
        if (size > 0x85A00000) {
            __set_errno(2);
            return raw < 0 ? underflowF() : overflowF();
        }
        isExtreme = true;
    }

    // x is a number of quarters of log 2 and a small rest.
    s32 quarters = toInt((raw < 0 ? -0.5f : 0.5f) + x * 5.77078f);
    f32 rest = x - (f32)quarters * 0.17327881f - (f32)quarters * 7.986546e-6f;
    f32 series = (0.99999994f + rest * (0.49999997f + rest * (0.16672924f + rest * 0.04168231f))) * rest;
    s32 index = quarters & 3;
    f32 result = data_006C386C[index] + data_006C387C[index] * series + data_006C385C[index];
    s32 exponent = quarters >> 2;
    if (!isExtreme) return flt(toUInt(1065353216.0f + (f32)exponent * 8388608.0f)) * result;

    // In two steps, because the power of two alone may be out of a float's range.
    s32 half = exponent / 2;
    result = flt((exponent - half) * 0x800000 + 0x3F800000) * (flt(half * 0x800000 + 0x3F800000) * result);
    if (bits(result) == 0) {
        __set_errno(2);
        return underflowF();
    }
    if (bits(result) == 0x7F800000) {
        __set_errno(2);
        return overflowF();
    }
    if (classifyFloat(bits(result)) == 4) underflowF();
    return result;
}
