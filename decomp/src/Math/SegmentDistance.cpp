#include "Math/SegmentDistance.hpp"

#include "Camera/CameraLimitRail.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// outRate is how far along the segment its closest point is, from 0 to 1.
f32 calcSegmentDistanceSq(sead::Vector3f* point, Segment3f* segment, f32* outRate)
{
    sead::Vector3f along;
    sead::Vector3f toPoint;
    f32 x;
    f32 nearestX;
    f32 nearestY;
    f32 nearestZ;
    along.setSub(segment->mEnd, segment->mStart);
    toPoint.setSub(*point, segment->mStart);
    f32 x9 = along.x;
    f32 y = along.y;
    f32 z = along.z;
    f32 rate = 0.0f;
    f32 dot = toPoint.x * x9 + toPoint.y * y + toPoint.z * z;
    if (!(dot <= rate)) {
        f32 lengthSq = x9 * x9 + y * y + z * z;
        if (!(dot >= lengthSq)) {
            rate = dot / lengthSq;
            f32 x13 = segment->mStart.x;
            f32 y2 = segment->mStart.y;
            f32 z2 = segment->mStart.z;
            nearestX = x13 + (segment->mEnd.x - x13) * rate;
            nearestY = y2 + (segment->mEnd.y - y2) * rate;
            nearestZ = z2 + (segment->mEnd.z - z2) * rate;
        } else {
            nearestX = segment->mEnd.x;
            rate = 1.0f;
            nearestY = segment->mEnd.y;
            nearestZ = segment->mEnd.z;
        }
    } else {
        nearestX = segment->mStart.x;
        nearestY = segment->mStart.y;
        nearestZ = segment->mStart.z;
    }
    if (outRate) *outRate = rate;
    f32 dx = nearestX - point->x;
    f32 dy = nearestY - point->y;
    f32 dz = nearestZ - point->z;
    return dx * dx + dy * dy + dz * dz;
}
