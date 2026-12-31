extern void __set_errno(s32);
extern const f32 data_006C388C[][2];
extern const f32 data_006C390C[];
extern const f32 data_006C394C[];
extern const f32 data_006C398C[];

// What the exponent says about the sign of a power with a negative base.
enum Parity { cParity_Fraction, cParity_Odd, cParity_Even };

static Parity getParity(s32 raw)
{
    s32 exponent = (u32)(raw << 1) >> 24;
    if (exponent < 0x7F) return cParity_Fraction;
    if (exponent >= 0x97) return cParity_Even;
    s32 one = 1 << (0x96 - exponent);
    if ((raw & (one - 1)) != 0) return cParity_Fraction;
    return (raw & one) != 0 ? cParity_Odd : cParity_Even;
}

// Only the upper bits of a number, so that a product of two of them is exact.
static f32 getUpperBits(f32 x)
{
    return flt((u32)(bits(x) + 0x800) >> 12 << 12);
}

static f32 copySign(f32 size, f32 sign)
{
    return flt((bits(size) & 0x7FFFFFFF) | (bits(sign) & 0x80000000));
}

// A result too large for a float. The sum is made at run time, because it depends on how the processor rounds.
static f32 overflowF()
{
    volatile f32 huge = 1.5845633e29f;
    return huge * huge;
}

static bool isNan(s32 raw)
{
    return (u32)(raw & 0x7FFFFFFF) > 0x7F800000;
}

static bool isSignalingNan(s32 raw)
{
    return (u32)((raw & 0x7FFFFFFF) - 0x7F800001) < 0x3FFFFF;
}

// The powers with a zero, an infinity or something that is no number at all.
static f32 powSpecialF(f32 x, f32 y)
{
    s32 rawX = bits(x);
    s32 rawY = bits(y);
    if (isSignalingNan(rawX) || isSignalingNan(rawY)) return x + y;
    if (rawX == 0x3F800000 || rawY << 1 == 0) return 1.0f;
    if (isNan(rawX) || isNan(rawY)) return x + y;
    if (rawX == 0x7F800000) return rawY < 0 ? 0.0f : flt(0x7F800000);

    Parity parity = getParity(rawY);
    if (rawX == (s32)0xFF800000) {
        if (rawY < 0) return parity == cParity_Odd ? -0.0f : 0.0f;
        return parity == cParity_Odd ? flt(0xFF800000) : flt(0x7F800000);
    }
    if (rawX == 0 || rawX == (s32)0x80000000) {
        bool isNegative = rawX != 0 && parity == cParity_Odd;
        if (rawY >= 0) return isNegative ? -0.0f : 0.0f;
        __set_errno(2);
        return isNegative ? 1.0f / x : 1.0f / 0.0f;
    }
    if (rawX == (s32)0xBF800000) return 1.0f;
    bool isLarge = (u32)(rawX << 1) >= 0x7F000000;
    return isLarge == rawY >= 0 ? flt(0x7F800000) : 0.0f;
}

// A number in two parts, for more digits than one float has.
struct TwoFloats {
    f32 mHigh;
    f32 mLow;
};

// The logarithm to the base 2, in sixteenths.
static TwoFloats getLog2(f32 x, s32 extraExponent)
{
    s32 raw = bits(x);
    TwoFloats log;
    if ((u32)(raw - 0x3F7FF000) <= 0x2000) {                                // almost 1
        f32 rest = (f32)((f64)x - 1.0);
        f32 high = rest * 23.085938f;
        f32 low = rest * -0.0028168457f - rest * rest * (0.5f - rest * (0.33333334f - rest * 0.25f)) * 23.08312f;
        log.mHigh = getUpperBits(high + low);
        log.mLow = high - log.mHigh + low;
        return log;
    }

    // x is a power of two, times a number of sixteenths from the table, times a rest close to 1.
    s32 sixteenths = (u32)(raw + 0x40000) >> 19;
    s32 exponent = (sixteenths >> 4 & 0xFF) - 0x7F;
    s32 index = sixteenths & 0xF;
    f32 mantissa = flt(raw - (exponent << 23));
    f32 center = 1.0f + (f32)index * 0.0625f;

    f32 sum = mantissa + center;
    f32 difference = mantissa - center;
    f32 sumHigh = getUpperBits(sum);
    f32 sumLow = center - sumHigh + mantissa;
    f32 inverse = 1.0f / sum;
    f32 high = getUpperBits(difference * inverse);
    f32 low = (difference - high * sumHigh - high * sumLow) * inverse;
    f32 square = (high + low) * (high + low);
    low = low + (0.33333334f + square * 0.20008275f) * square * (high + low);

    f32 upper = getUpperBits(high + low);
    low = high - upper + low;
    high = upper * 46.171875f;
    low = upper * -0.0056336913f + low * 46.16624f;
    upper = getUpperBits(high + low);
    low = high - upper + low;

    const f32* entry = data_006C388C[index];
    f32 whole = (f32)((exponent + extraExponent) * 16);
    log.mHigh = getUpperBits(low + entry[1] + upper + entry[0] + whole);
    log.mLow = low - (log.mHigh - whole - entry[0] - upper - entry[1]);
    return log;
}

f32 powf(f32 x, f32 y)
{
    s32 rawX = bits(x);
    s32 rawY = bits(y);
    s32 sizeX = rawX & 0x7FFFFFFF;
    s32 exponentY = (u32)(rawY << 1) >> 24;
    if (exponentY == 0xFF) return powSpecialF(x, y);
    if (exponentY == 0xFE) {
        y = flt(rawY - 0x800000);                                           // still far too large for any result
    } else if (exponentY < 0x3E) {
        if (y == 0.0f) {
            if (sizeX != 0 && sizeX < 0x7F800000) return 1.0f;
        } else {
            rawY = (rawY & 0x80000000) | 0x1F800000;                        // so small that the result is 1 anyway
            y = flt(rawY);
        }
    }
    if (sizeX == 0 || sizeX >= 0x7F800000) return powSpecialF(x, y);

    s32 extraExponent = 0;
    if (sizeX < 0x800000) {
        extraExponent = -27;
        x *= 134217728.0f;
    }
    f32 sign = 1.0f;
    if (bits(x) < 0) {
        x = __builtin_fabsf(x);
        Parity parity = getParity(rawY);
        if (parity == cParity_Fraction) {
            __set_errno(1);
            return 0.0f / 0.0f;
        }
        if (parity == cParity_Odd) sign = -1.0f;
    }

    TwoFloats log = getLog2(x, extraExponent);
    f32 highY = getUpperBits(y);
    f32 lowY = y - highY;
    f32 low = log.mHigh * lowY + log.mLow * (highY + lowY);
    f32 high = getUpperBits(log.mHigh * highY + low);
    low = log.mHigh * highY - high + low;

    s32 sixteenths = toInt((high + low < 0.0f ? -0.5f : 0.5f) + (high + low));
    f32 rest = high - (f32)sixteenths + low;
    f32 series = (0.0433217f + rest * (0.0009384123f + rest * 1.35512055e-5f)) * rest;
    s32 index = sixteenths & 0xF;
    f32 result = data_006C394C[index] + data_006C398C[index] * series + data_006C390C[index];
    f32 exponent = (f32)(sixteenths >> 4);
    if (__builtin_fabsf(exponent) < 126.0f) return flt(floatBitsToUInt(bits((exponent + 127.0f) * 8388608.0f))) * (sign * result);

    bool isTooLarge = exponent >= 0.0f;
    if (__builtin_fabsf(exponent) < 192.0f) {
        // In two steps, because the power of two alone may be out of a float's range.
        s32 whole = toInt(exponent);
        s32 half = whole / 2;
        result = flt(half * 0x800000 + 0x3F800000) * (sign * result) * flt((whole - half) * 0x800000 + 0x3F800000);
        isTooLarge = (bits(result) & 0x7FFFFFFF) == 0x7F800000;
        if (!isTooLarge && (bits(result) & 0x7FFFFFFF) != 0) {
            if (classifyFloat(bits(result)) == 4) underflowF();
            return result;
        }
    }
    __set_errno(2);
    return copySign(isTooLarge ? overflowF() : underflowF(), sign);
}
