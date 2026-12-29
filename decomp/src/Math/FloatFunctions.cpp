#include "Math/FloatFunctions.hpp"

#include "Cutscene/DemoScriptFind.hpp"
#include "Library/GxCommands.hpp"
#include "Raw.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern const f32 data_006C385C[];
extern const f32 data_006C386C[];
extern const f32 data_006C387C[];
extern const f32 data_006C388C[][2];
extern const f32 data_006C390C[];
extern const f32 data_006C394C[];
extern const f32 data_006C398C[];
extern const u32 data_006C3A04[];

// The C library's cosf.
f32 cosF(f32 angle)
{
    s32 quadrant;
    s32 raw = bits(angle);
    if ((u32)(raw << 1) < 0x7E921FB6) {
        quadrant = (u32)(raw << 1) < 0x73000000 ? -1 : 0;                    // so small that nothing has to be worked out
    } else if ((u32)(raw & 0x7FFFFFFF) < 0x46490E49) {
        f32 turns = angle * 0.63661975f;
        turns = raw < 0 ? turns - 8388608.0f + 8388608.0f : turns + 8388608.0f - 8388608.0f;
        quadrant = toInt(turns) & 3;
        angle = angle - turns * 1.5703125f - turns * 0.0004837513f - turns * 7.5495336e-8f - turns * 2.563344e-12f;
    } else {
        angle = reduceAngleF(&quadrant, raw, angle);
    }
    if (quadrant < 0) {
        u32 size = bits(angle) << 1;
        if (size > 0xFF000000) return angle + angle;
        if (size == 0xFF000000) {
            __set_errno(1);
            return 0.0f / 0.0f;
        }
        return 1.0f;
    }
    f32 square = angle * angle;
    if ((quadrant & 1) == 0) {
        f32 result = 1.0f + square * (-0.49999896f + square * (0.041656293f + square * -0.0013597823f));
        return (quadrant & 2) != 0 ? -result : result;
    }
    f32 result = angle + angle * ((-0.16666651f + square * (0.008331979f - square * 0.00019495636f)) * square);
    return (quadrant & 2) != 0 ? result : -result;
}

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

f32 floorF(f32 x)
{
    s32 valueBits = bits(x);
    s32 exponent = (s32)((u32)(valueBits << 1) >> 0x18) - 0x7F;
    if (exponent >= 0x17) return x;
    if (exponent >= 0) {
        if ((valueBits & lsr(0x7FFFFF, exponent)) == 0) return x;
        if (0.0f < x + 1e30f) {
            if (valueBits < 0) valueBits += lsr(0x800000, exponent);
            valueBits &= ~lsr(0x7FFFFF, exponent);
        }
    } else if (0.0f < x + 1e30f) {
        if (valueBits >= 0) {
            valueBits = 0;
        } else if (valueBits != (s32)(s32)0x80000000) {
            valueBits = (s32)(s32)0xBF800000;
        }
    }
    return flt(valueBits);
}

f32 fmodF(f32 x, f32 y)
{
    s32 v = 0x7F800000 - (bits(x) & 0x7FFFFFFF);
    if ((s32)((u32)v >> 0x1F) == 0) {
        s32 v2 = 0x7F800000 - (bits(y) & 0x7FFFFFFF);
        if ((s32)((u32)v2 >> 0x1F) == 0 && ((s32)(s32)0xFF000000 == bits(x) << 1 || bits(y) << 1 == 0)) {
            __set_errno(1);
            return 0.0f / 0.0f;
        }
    }
    f32 remainder = flt(_frem(bits(x), bits(y)));
    if ((u8)~((u32)bits(remainder) >> 0x17) == 0) return remainder;
    if ((bits(x) & (s32)0x80000000) == (bits(remainder) & (s32)0x80000000)) return remainder;
    return remainder - flt(bits(remainder) & (s32)0x80000000 | bits(y) & 0x7FFFFFFF);
}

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

// The C library's sinf.
f32 sinF(f32 angle)
{
    s32 quadrant;
    s32 raw = bits(angle);
    if ((u32)(raw << 1) < 0x7E921FB6) {
        quadrant = (u32)(raw << 1) < 0x73000000 ? -1 : 0;                    // so small that nothing has to be worked out
    } else if ((u32)(raw & 0x7FFFFFFF) < 0x46490E49) {
        f32 turns = angle * 0.63661975f;
        turns = raw < 0 ? turns - 8388608.0f + 8388608.0f : turns + 8388608.0f - 8388608.0f;
        quadrant = toInt(turns) & 3;
        angle = angle - turns * 1.5703125f - turns * 0.0004837513f - turns * 7.5495336e-8f - turns * 2.563344e-12f;
    } else {
        angle = reduceAngleF(&quadrant, raw, angle);
    }
    if (quadrant < 0) {
        u32 size = bits(angle) << 1;
        if (size > 0xFF000000) return angle + angle;
        if (size == 0xFF000000) {
            __set_errno(1);
            return 0.0f / 0.0f;
        }
        if (classifyFloat(bits(angle)) == 4) underflowF();
        return angle;
    }
    f32 square = angle * angle;
    f32 result = (quadrant & 1) != 0 ? 1.0f + square * (-0.49999896f + square * (0.041656293f + square * -0.0013597823f)) : angle + angle * ((-0.16666651f + square * (0.008331979f - square * 0.00019495636f)) * square);
    return (quadrant & 2) != 0 ? -result : result;
}

f32 tanF(f32 radians)
{
    s32 quadrant;
    s32 raw = bits(radians);
    if ((u32)(raw << 1) < 0x7E921FB6) {
        quadrant = (u32)(raw << 1) < 0x73000000 ? -1 : 0;                    // so small that nothing has to be worked out
    } else if ((u32)(raw & 0x7FFFFFFF) < 0x46490E49) {
        f32 turns = radians * 0.63661975f;
        turns = raw < 0 ? turns - 8388608.0f + 8388608.0f : turns + 8388608.0f - 8388608.0f;
        quadrant = toInt(turns) & 3;
        radians = radians - turns * 1.5703125f - turns * 0.0004837513f - turns * 7.5495336e-8f - turns * 2.563344e-12f;
    } else {
        radians = reduceAngleF(&quadrant, raw, radians);
    }
    if (quadrant < 0) {
        u32 size = bits(radians) << 1;
        if (size > 0xFF000000) return radians + radians;
        if (size == 0xFF000000) {
            __set_errno(1);
            return 0.0f / 0.0f;
        }
        if (classifyFloat(bits(radians)) == 4) underflowF();
        return radians;
    }
    f32 square = radians * radians;
    f32 result = radians + radians * ((0.33332947f + square * (0.13342746f + square * (0.05315177f + square * (0.025203008f + square * (0.0020511774f + square * 0.009943421f))))) * square);
    return (quadrant & 1) != 0 ? -1.0f / result : result;
}

f32 underflowF()
{
    return 2.524355e-29f * 2.524355e-29f;
}

// For angles too large to subtract the quarter turns directly; gives what is left and which quarter it is.
f32 reduceAngleF(s32* outQuadrant, s32 bits, f32 angle)
{
    if ((u32)(bits << 1) >= 0xFF000000) {                                    // infinity or not a number
        *outQuadrant = -1;
        return angle;
    }
    // The table holds the binary digits of 2 / pi: three words of them, from where the angle's exponent says.
    u32 mantissa = 0x80000000 | bits << 8;
    s32 exponent = (((u32)bits << 1) >> 24) - 0x78;
    s32 shift = exponent & 31;
    const u32* digits = &data_006C3A04[exponent >> 5];
    u32 first = digits[0] << shift | (shift ? digits[1] >> (32 - shift) : 0);
    u32 second = digits[1] << shift | (shift ? digits[2] >> (32 - shift) : 0);
    u32 third = digits[2] << shift | (shift ? digits[3] >> (32 - shift) : 0);
    u64 low = (u64)second * mantissa + ((u64)third * mantissa >> 32);
    u64 high = (u64)first * mantissa + (low >> 32);
    u32 quadrant = ((u32)(high >> 32) + 0x20) >> 6;
    *outQuadrant = quadrant;
    f32 upper = (f32)(s32)((u32)(high >> 32) << 26 | (u32)high >> 19 << 13);
    f32 middle = (f32)((u32)high << 13) * 1.9073486e-6f;
    f32 rest = (f32)(u32)low * 3.637979e-12f;
    f32 rounded = flt((u32)(::bits(upper + middle + rest) + 0x800) >> 12 << 12);
    rest = rest - (rounded - upper - middle);
    f32 result = rounded * 1.12649703e-13f + rest * 3.6572953e-10f + rounded * 3.6561687e-10f;
    if (bits < 0) {
        *outQuadrant = 0x10000000 - quadrant;
        return -result;
    }
    return result;
}

void func_00591B08()
{

}
