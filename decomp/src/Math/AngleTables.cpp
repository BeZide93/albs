#include "Math/AngleTables.hpp"

#include "Math/AtanTableEntry.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern f32 sExpTable[66];
extern f32 sLogTable[514];
extern AtanTableEntry sAtanTable[129];

s32 getAngle(f32 x, f32 z)
{
    s32 angle;
    if (z == 0.0f && x == 0.0f) {
        angle = 0;
    } else {
        if (!(z >= 0.0f)) {
            if (!(x >= 0.0f)) {
                if (!(z <= x)) return (s32)(s32)0xC0000000 - atanTable(z / x);
                return atanTable(x / z) + (s32)(s32)0x80000000;
            }
            if (!(-z >= x)) return atanTable(-z / x) + 0x40000000;
            return (s32)(s32)0x80000000 - atanTable(x / -z);
        }
        if (!(x >= 0.0f)) {
            if (!(z >= -x)) return atanTable(z / -x) + (s32)(s32)0xC0000000;
            return -atanTable(-x / z);
        }
        if (z >= x) return atanTable(x / z);
        angle = 0x40000000 - atanTable(z / x);
    }
    return angle;
}

s32 atanTable(f32 ratio)
{
    f32 x = ratio * 128.0f;
    AtanTableEntry* atanTableEntry = &sAtanTable[toInt(x)];
    return toUInt(atanTableEntry->mStep * (x - (f32)toInt(x))) + atanTableEntry->mAngle;
}

// e to the power of x, from a table with 32 steps.
f32 expTable(f32 x)
{
    s32 exponent = (s16)toInt(1.442695f * x);
    f32 tablePos = (0.6931472f + (x - (f32)exponent * 0.6931472f)) * 23.08312f;
    f32* entry = &sExpTable[(u16)toUInt(tablePos) * 2];
    return flt(bits(*entry + (tablePos - (f32)(u32)(u16)toUInt(tablePos)) * entry[1]) + (exponent << 0x17) & 0x7FFFFFFF);
}

// The natural logarithm of x, from a table with 256 steps.
f32 logTable(f32 x)
{
    f32 tablePos = (flt(bits(x) & 0x3FFFFFFF | 0x3F800000) - 1.0f) * 256.0f;
    f32* entry = &sLogTable[(u16)toUInt(tablePos) * 2];
    return *entry + (tablePos - (f32)(u32)(u16)toUInt(tablePos)) * entry[1] + (f32)(s32)((s32)((u32)(bits(x) << 1) >> 0x18) - 0x7F) * 0.6931472f;
}
