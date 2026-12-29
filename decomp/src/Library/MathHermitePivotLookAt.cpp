#include "Library/MathHermitePivotLookAt.hpp"

#include "Gfx/Matrix44f.hpp"
#include "Math/Interpolation.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

f32 hermite(f32 from, f32 fromSlope, f32 to, f32 toSlope, f32 rate)
{
    f32 x = rate * rate - rate;
    f32 x2 = rate * rate - x * rate * 2.0f;
    return from - x2 * from + x2 * to + (x * rate - x) * fromSlope + x * rate * toSlope;
}

// Hermite interpolation whose slopes are per frame.
f32 hermiteOverFrames(f32 from, f32 fromSlope, f32 to, f32 toSlope, f32 frame, f32 frameNum)
{
    f32 rate = frame / frameNum;
    f32 rateMinusOne = rate - 1.0f;
    return from + (from - to) * (rate * 2.0f - 3.0f) * (rate * rate) + frame * rateMinusOne * (rateMinusOne * fromSlope + rate * toSlope);
}

// Turns a projection matrix for the way the screen is built in.
void nn::math::MTX44Pivot(sead::Matrix44f* matrix, s32 posture)
{
    f32 m;
    if (posture != 0 && posture != 4) {
        if (posture == 2) {
            f32 x = -matrix->m[0][1];
            f32 x2 = -matrix->m[0][2];
            f32 x3 = -matrix->m[0][3];
            f32 x4 = -matrix->m[1][3];
            f32 x5 = -matrix->m[1][0];
            f32 x6 = -matrix->m[1][1];
            f32 x7 = -matrix->m[1][2];
            matrix->m[0][0] = -matrix->m[0][0];
            matrix->m[0][1] = x;
            matrix->m[0][2] = x2;
            matrix->m[0][3] = x3;
            matrix->m[1][0] = x5;
            matrix->m[1][1] = x6;
            matrix->m[1][2] = x7;
            matrix->m[1][3] = x4;
            return;
        }
        if (posture == 3) {
            m = matrix->m[0][0];
            f32 x8 = -matrix->m[1][3];
            f32 m2 = matrix->m[0][2];
            f32 m3 = matrix->m[0][3];
            f32 x9 = -matrix->m[1][0];
            f32 x10 = -matrix->m[1][2];
            f32 x11 = -matrix->m[1][1];
            matrix->m[1][1] = matrix->m[0][1];
            matrix->m[0][0] = x9;
            matrix->m[0][1] = x11;
            matrix->m[0][2] = x10;
            matrix->m[0][3] = x8;
            matrix->m[1][0] = m;
            matrix->m[1][2] = m2;
            matrix->m[1][3] = m3;
            return;
        }
        f32 m4 = matrix->m[0][1];
        f32 m5 = matrix->m[1][0];
        f32 m6 = matrix->m[1][1];
        f32 m7 = matrix->m[1][2];
        f32 m8 = matrix->m[1][3];
        f32 x12 = -matrix->m[0][0];
        f32 x13 = -matrix->m[0][2];
        matrix->m[1][3] = -matrix->m[0][3];
        matrix->m[0][0] = m5;
        matrix->m[0][1] = m6;
        matrix->m[0][2] = m7;
        matrix->m[0][3] = m8;
        matrix->m[1][0] = x12;
        matrix->m[1][1] = -m4;
        matrix->m[1][2] = x13;
    }
}

void nn::math::MTX34LookAt(sead::Matrix34f* out, sead::Vector3f* position, sead::Vector3f* up, sead::Vector3f* target)
{
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    f32 backX = x - target->x;
    f32 backY = y - target->y;
    f32 backZ = z - target->z;
    f32 z2 = up->z;
    f32 x5 = up->x;
    f32 inverseDistance = 1.0f / __builtin_sqrtf(backX * backX + backY * backY + backZ * backZ);
    f32 y2 = up->y;
    f32 rightX = y2 * (backZ * inverseDistance) - z2 * (backY * inverseDistance);
    f32 rightZ = x5 * (backY * inverseDistance) - y2 * (backX * inverseDistance);
    f32 rightY = z2 * (backX * inverseDistance) - x5 * (backZ * inverseDistance);
    f32 inverseLength = 1.0f / __builtin_sqrtf(rightX * rightX + rightY * rightY + rightZ * rightZ);
    out->m[0][0] = rightX * inverseLength;
    out->m[0][1] = rightY * inverseLength;
    out->m[0][2] = rightZ * inverseLength;
    out->m[2][0] = backX * inverseDistance;
    out->m[2][1] = backY * inverseDistance;
    out->m[2][2] = backZ * inverseDistance;
    f32 upX = backY * inverseDistance * (rightZ * inverseLength) - backZ * inverseDistance * (rightY * inverseLength);
    f32 upY = backZ * inverseDistance * (rightX * inverseLength) - backX * inverseDistance * (rightZ * inverseLength);
    f32 upZ = backX * inverseDistance * (rightY * inverseLength) - backY * inverseDistance * (rightX * inverseLength);
    out->m[1][0] = upX;
    out->m[1][1] = upY;
    out->m[1][2] = upZ;
    out->m[0][3] = -(x * (rightX * inverseLength) + y * (rightY * inverseLength) + z * (rightZ * inverseLength));
    out->m[1][3] = -(x * upX + y * upY + z * upZ);
    out->m[2][3] = -(x * (backX * inverseDistance) + y * (backY * inverseDistance) + z * (backZ * inverseDistance));
}
