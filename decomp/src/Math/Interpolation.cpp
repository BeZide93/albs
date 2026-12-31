#include "Math/Interpolation.hpp"

#include "Library/MathHermitePivotLookAt.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Types.hpp"

s32 angleOf(const sead::Vector3f& direction)
{
    s32 angle;
    f32 z = direction.z;
    f32 x = direction.x;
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

bool chaseRate(f32* value, f32 target, f32 rate, f32 min, f32 max)
{
    f32 step = (target - *value) * rate;
    if (!(step > 0.0f)) step = -step;
    if (step < min) {
        step = min;
    } else if (step > max) {
        step = max;
    }
    return chase(value, target, step);
}

f32 hermite(f32 t, f32 startTime, f32 startValue, f32 startSlope, f32 endTime, f32 endValue, f32 endSlope)
{
    f32 rate = (t - startTime) / (endTime - startTime);
    f32 x2 = rate * rate - rate;
    f32 x3 = rate * rate - x2 * rate * 2.0f;
    return startValue - x3 * startValue + x3 * endValue + (x2 * rate - x2) * startSlope + x2 * rate * endSlope;
}
