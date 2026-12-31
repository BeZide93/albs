#include "Math/Acos.hpp"

#include "Library/GxCommands.hpp"
#include "Library/NngxDisplayTransfer.hpp"
#include "Math/FloatFunctions.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

f32 acosF(f32 x)
{
    f32 x3;
    f32 x4;
    s32 xBits = bits(x);
    f32 x2 = 0.0f;
    if ((u32)((xBits << 1) + (s32)(s32)0x9A000000) > 0x19000000) {
        if (0x66000000 > (u32)(xBits << 1)) return 1.5707964f;
        if ((u32)(s32)(s32)0xFF000000 < (u32)(xBits << 1)) return x + x;
        __set_errno(1);
        return x2 / x2;
    }
    if (0x7E000000 >= (u32)(xBits << 1)) {
        x3 = x * x;
        x4 = 1.5703125f;
        x2 = 0.0004838268f;
    } else {
        x3 = (1.0f - __builtin_fabsf(x)) * 0.5f;
        f32 x9 = flt(sqrtBits(bits(x3)));
        if ((xBits & (s32)0x80000000) == 0) {
            x4 = x2;
        } else {
            x9 = -x9;
            x4 = 3.140625f;
            x2 = 0.0009676536f;
        }
        x = x9 * -2.0f;
    }
    return x2 - x - x * x3 * (0.16666673f + x3 * (0.07498761f + x3 * (0.045020215f + x3 * (0.026433362f + x3 * 0.038328305f)))) + x4;
}

f32 atan2F(f32 y, f32 x)
{
    f32 x4;
    f32 x6;
    f32 x3;
    s32 yBits = bits(y);
    s32 xBits = bits(x);
    if ((u32)((yBits << 1) + (s32)(s32)0xE8000000) >= (u32)(s32)(s32)0xE5000000 || (u32)((xBits << 1) + (s32)(s32)0xE8000000) >= (u32)(s32)(s32)0xE5000000) {
        if ((u32)(s32)(s32)0xFF000000 < (u32)(yBits << 1) || (u32)(s32)(s32)0xFF000000 < (u32)(xBits << 1)) return y + x;
        if ((yBits | xBits) << 1 == 0) {
            xBits |= 0x7F800000;
        } else {
            if ((s32)(s32)0xFF000000 != yBits << 1 || (s32)(s32)0xFF000000 != xBits << 1) {
                if ((s32)(s32)0xFF000000 == yBits << 1 || xBits << 1 == 0) {
                    yBits |= 0x7F800000;
                    xBits &= (s32)0x80000000;
                    goto L2D;
                }
                s32 v3 = xBits << 1;
                if ((v3 ^ yBits << 1) < 0) goto L2D;
                f32 x2 = v3 >= 0 ? 4294967296.0f : 2.3283064e-10f;
                y *= x2;
                x *= x2;
                yBits = bits(y);
                xBits = bits(x);
                goto L2D;
            }
            yBits &= ~0x40000000;
            y = flt(yBits);
            xBits &= ~0x40000000;
        }
        x = flt(xBits);
    }
L2D:;
    s32 v4 = yBits << 1;
    s32 v5 = ((u32)v4 >> 0x18) - ((u32)(xBits << 1) >> 0x18);
    if (v5 > 0x1B) return (yBits & (s32)0x80000000) != 0 ? -1.5707964f : 1.5707964f;
    if (v5 < -0x1A) {
        if ((xBits & (s32)0x80000000) != 0) return (yBits & (s32)0x80000000) != 0 ? -3.1415927f : 3.1415927f;
        f32 x9 = y / x;
        s32 v9 = classifyFloat(bits(x9));
        if (v9 == 4) underflowF();
        return x9;
    }
    if ((u32)v4 <= (u32)(xBits << 1)) {
        if ((xBits & (s32)0x80000000) == 0) {
            x3 = 0.0f;
            x4 = x3;
        } else if ((yBits & (s32)0x80000000) != 0) {
            x4 = -3.140625f;
            x3 = -0.0009676536f;
        } else {
            x4 = 3.140625f;
            x3 = 0.0009676536f;
        }
    } else {
        f32 x5 = x;
        s32 v6 = xBits;
        x = -y;
        s32 v7 = yBits & (s32)0x80000000;
        xBits = yBits ^ (s32)0x80000000;
        yBits = v6;
        y = x5;
        if (v7 != 0) {
            x4 = -1.5703125f;
            x3 = -0.0004838268f;
        } else {
            x4 = 1.5703125f;
            x3 = 0.0004838268f;
        }
    }
    if ((u32)((xBits - yBits) * 2) >= 0x1000000) {
        x6 = y / x;
    } else {
        s32 v8 = (yBits ^ xBits) & (s32)0x80000000;
        f32 x7 = v8 != 0 ? -0.5f : 0.5f;
        if (v8 != 0) {
            x3 -= 0.000024562125f;
            x4 -= 0.46362305f;
        } else {
            x3 += 0.000024562125f;
        }
        f32 x8 = y;
        if (v8 == 0) x4 += 0.46362305f;
        x6 = (x8 - x7 * x) / (x + y * x7);
    }
    return x3 + x6 * (x6 * x6) * (-0.33333325f + x6 * x6 * (0.19998313f + x6 * x6 * (-0.14229225f + x6 * x6 * (0.104355924f + x6 * x6 * -0.056073356f)))) + x6 + x4;
}
