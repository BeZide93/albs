#include "Math/InterpolateHermite.hpp"

#include "Math/Vector.hpp"
#include "Types.hpp"

void interpolateHermite(sead::Vector3f* out, sead::Vector3f* start, sead::Vector3f* end, f32 time, f32 startTime, f32 startSlope, f32 endTime, f32 endSlope)
{
    f32 x = start->x;
    f32 x2 = end->x;
    if (x == x2) {
        out->x = x;
    } else {
        f32 rateX = (time - startTime) / (endTime - startTime);
        f32 x4 = rateX * rateX - rateX;
        f32 x5 = rateX * rateX - x4 * rateX * 2.0f;
        out->x = x - x5 * x + x5 * x2 + (x4 * rateX - x4) * startSlope + x4 * rateX * endSlope;
    }
    f32 y = start->y;
    f32 y2 = end->y;
    if (y == y2) {
        out->y = y;
    } else {
        f32 rateY = (time - startTime) / (endTime - startTime);
        f32 x7 = rateY * rateY - rateY;
        f32 x8 = rateY * rateY - x7 * rateY * 2.0f;
        out->y = y - x8 * y + x8 * y2 + (x7 * rateY - x7) * startSlope + x7 * rateY * endSlope;
    }
    f32 z = start->z;
    f32 z2 = end->z;
    if (z == z2) {
        out->z = z;
    } else {
        f32 rateZ = (time - startTime) / (endTime - startTime);
        f32 x10 = rateZ * rateZ - rateZ;
        f32 x11 = rateZ * rateZ - x10 * rateZ * 2.0f;
        out->z = z - x11 * z + x11 * z2 + (x10 * rateZ - x10) * startSlope + x10 * rateZ * endSlope;
    }
}
