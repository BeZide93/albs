#include "Math/CurveFunctions.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Math/CurveDataInfo.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

KimoPositions::KimoPositions()
{
    mNum = 0;
    mPositions = NULL;
}

ShapeTriangles::ShapeTriangles()
{
    mNum = 0;
    mTriangles = NULL;
}

// The value whose turn it is, without a transition.
f32 curveStep(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    return floats[toInt((f32)(info->mUsedNum - 1) * rate)];
}

// Pairs of a value and a slope, at equal distances.
f32 curveHermit(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    f32 value;
    u8 usedNum = info->mUsedNum;
    if ((usedNum & 1) != 0) {
        value = 0.0f;
    } else if (rate < 0.0f) {
        value = *floats;
    } else {
        s32 lastIndex = (s32)(usedNum >> 1) - 1;
        s32 index = toInt(rate * (f32)lastIndex);
        f32 t_ = rate * (f32)lastIndex - (f32)index;
        if (index >= lastIndex) {
            value = floats[index * 2];
        } else {
            f32* point = &floats[index * 2];
            f32 x2 = t_ * 2.0f;
            f32 x3 = t_ * 3.0f;
            f32 x4 = t_ * t_ * t_;
            value = *point * (x2 * t_ * t_ - x3 * t_ + 1.0f) + point[2] * (t_ * -2.0f * t_ * t_ + x3 * t_) + point[1] * (x4 - x2 * t_ + t_) + point[3] * (x4 - t_ * t_);
        }
    }
    return value;
}

// Values at equal distances with straight lines between them.
f32 curveLinear(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    f32 value;
    if (rate < 0.0f) {
        value = *floats;
    } else {
        s32 lastIndex = info->mUsedNum - 1;
        s32 index = toInt(rate * (f32)lastIndex);
        if (index >= lastIndex) {
            value = floats[index];
        } else {
            f32* point = &floats[index];
            f32 start = *point;
            value = start + (point[1] - start) * (rate * (f32)lastIndex - (f32)index);
        }
    }
    return value;
}

// Pairs of a time and a value, without a transition.
f32 curveStep2D(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    s32 pointNum = info->mUsedNum / 2;
    s32 last = pointNum * 2 - 2;
    if (floats[0] >= rate) return floats[1];
    if (floats[last] <= rate) return floats[last + 1];
    for (s32 i = 0; i < pointNum; i++) {
        s32 offset = i * 2;
        if (floats[offset + 2] > rate) return floats[offset + 1];
    }
    return 0.0f;
}

f32 curveSinPow2(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    f32 sine = sinF(*floats * (rate * 6.2831855f));
    return floats[1] * (sine * sine);
}

// Triples of a time, a value and a slope.
f32 curveHermit2D(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    s32 pointNum = info->mUsedNum / 3;
    s32 last = (pointNum - 1) * 3;
    if (floats[0] >= rate) return floats[1];
    if (floats[last] <= rate) return floats[last + 1];
    for (s32 i = 0; i < pointNum; i++) {
        s32 offset = i * 3;
        if (floats[offset + 3] > rate) {
            f32 t = (rate - floats[offset]) / (floats[offset + 3] - floats[offset]);
            return floats[offset + 1] * (t * 2.0f * t * t - t * 3.0f * t + 1.0f)
                + floats[offset + 4] * (t * -2.0f * t * t + t * 3.0f * t)
                + floats[offset + 2] * (t * t * t - t * 2.0f * t + t)
                + floats[offset + 5] * (t * t * t - t * t);
        }
    }
    return 0.0f;
}

// Pairs of a time and a value, with straight lines between them.
f32 curveLinear2D(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    s32 pointNum = info->mUsedNum / 2;
    s32 last = pointNum * 2 - 2;
    if (floats[0] >= rate) return floats[1];
    if (floats[last] <= rate) return floats[last + 1];
    for (s32 i = 0; i < pointNum; i++) {
        s32 offset = i * 2;
        if (floats[offset + 2] > rate) {
            f32 t = (rate - floats[offset]) / (floats[offset + 2] - floats[offset]);
            return floats[offset + 1] + (floats[offset + 3] - floats[offset + 1]) * t;
        }
    }
    return 0.0f;
}

f32 curveHermit2DSmooth(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    s32 pointNum = info->mUsedNum / 3;
    s32 last = (pointNum - 1) * 3;
    if (floats[0] >= rate) return floats[1];
    if (floats[last] <= rate) return floats[last + 1];
    for (s32 i = 0; i < pointNum; i++) {
        s32 offset = i * 3;
        if (floats[offset + 3] > rate) {
            f32 length = floats[offset + 3] - floats[offset];
            f32 t = (rate - floats[offset]) / length;
            return floats[offset + 1] * (t * 2.0f * t * t - t * 3.0f * t + 1.0f)
                + floats[offset + 4] * (t * -2.0f * t * t + t * 3.0f * t)
                + floats[offset + 2] * ((t * t * t - t * 2.0f * t + t) * length)
                + floats[offset + 5] * ((t * t * t - t * t) * length);
        }
    }
    return 0.0f;
}

// Was not made for this console: always 0.
f32 curveNonuniformSpline(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    return 0.0f;
}

f32 curveCos(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    f32 cosine = cosF(*floats * (rate * 6.2831855f));
    return cosine * floats[1];
}

f32 curveSin(sead::hostio::CurveDataInfo* info, f32* floats, f32 rate)
{
    f32 sine = sinF(*floats * (rate * 6.2831855f));
    return sine * floats[1];
}

s32 compareTargetOrder(ActivateTarget* a, ActivateTarget* b)
{
    s32 result;
    s16 orderA = a->mOrder;
    s16 orderB = b->mOrder;
    if (orderA == orderB) {
        result = 0;
        if (orderA >= orderB) return result;
    } else if (orderA > orderB) {
        result = 1;
        return result;
    }
    result = -1;
    return result;
}

void constructVector2f_0068A3E8(sead::Vector2f* vector)
{

}

bool setLength(sead::Vector3f* vector, f32 length)
{
    s32 isDone;
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    f32 oldLength = __builtin_sqrtf(x * x + y * y + z * z);
    if (!(oldLength > 0.0f)) {
        isDone = length != 0.0f ? 0 : 1;
    } else {
        f32 scale = length / oldLength;
        isDone = 1;
        vector->x = x * scale;
        vector->y = y * scale;
        vector->z = z * scale;
    }
    return isDone;
}

// Returns how long the vector was; out stays as it was if that is 0.
f32 calcNormalized(sead::Vector3f* out, sead::Vector3f* vector)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    f32 length = __builtin_sqrtf(x * x + y * y + z * z);
    if (length > 0.0f) {
        f32 scale = 1.0f / length;
        out->x = x * scale;
        out->y = vector->y * scale;
        out->z = vector->z * scale;
    }
    return length;
}

bool chasePosition(sead::Vector3f* position, sead::Vector3f* target, f32 step)
{
    sead::Vector3f direction;
    f32 x;
    direction.setSub(*target, *position);
    f32 x5 = direction.x;
    f32 y = direction.y;
    f32 z = direction.z;
    f32 distance = __builtin_sqrtf(x5 * x5 + y * y + z * z);
    if (distance <= step) {
        *position = *target;
        return true;
    }
    f32 scale = 1.0f / distance;
    direction.x = x5 * scale;
    direction.y = y * scale;
    direction.z = z * scale;
    position->setMulAdd(step, direction, *position);
    return false;
}

void lerp(sead::Vector3f* out, sead::Vector3f* from, sead::Vector3f* to, f32 rate)
{
    f32 x = from->x;
    out->x = x + (to->x - x) * rate;
    f32 y = from->y;
    out->y = y + (to->y - y) * rate;
    f32 z = from->z;
    out->z = z + (to->z - z) * rate;
}

void constructVector3f(sead::Vector3f* vector)
{

}
