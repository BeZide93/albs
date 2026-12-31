#include "Collision/CollisionShapeCapsule.hpp"
#include "Types.hpp"

void CollisionShapeCapsule::updateBounds()
{
    f32 y;
    f32 radius = mRadius;
    mMin.x = 3.40282347e38f;
    mMin.y = 3.40282347e38f;
    mMin.z = 3.40282347e38f;
    mMax.x = -3.40282347e38f;
    mMax.y = -3.40282347e38f;
    mMax.z = -3.40282347e38f;
    f32 startX = mStart.x;
    f32 minX = mMin.x;
    y = mStart.y;
    f32 startZ = mStart.z;
    f32 minY = mMin.y;
    if (minX > startX) minX = startX;
    mMin.x = minX;
    f32 minZ = mMin.z;
    if (minY > y) minY = y;
    mMin.y = minY;
    f32 oldMaxX = mMax.x;
    if (minZ > startZ) minZ = startZ;
    mMin.z = minZ;
    if (oldMaxX > startX) startX = oldMaxX;
    f32 oldMaxY = mMax.y;
    mMax.x = startX;
    f32 oldMaxZ = mMax.z;
    if (oldMaxY > y) y = oldMaxY;
    mMax.y = y;
    if (oldMaxZ > startZ) startZ = oldMaxZ;
    mMax.z = startZ;
    f32 minX2 = mMin.x;
    f32 endX = mEnd.x;
    f32 endY = mEnd.y;
    f32 endZ = mEnd.z;
    f32 minY2 = mMin.y;
    if (minX2 > endX) minX2 = endX;
    mMin.x = minX2;
    f32 minZ2 = mMin.z;
    if (minY2 > endY) minY2 = endY;
    mMin.y = minY2;
    f32 x6 = mMax.x;
    if (minZ2 > endZ) minZ2 = endZ;
    mMin.z = minZ2;
    if (x6 > endX) endX = x6;
    f32 oldMaxY2 = mMax.y;
    mMax.x = endX;
    f32 oldMaxZ2 = mMax.z;
    if (oldMaxY2 > endY) endY = oldMaxY2;
    mMax.y = endY;
    if (oldMaxZ2 > endZ) endZ = oldMaxZ2;
    mMax.z = endZ;
    f32 expandedMinY = mMin.y - radius;
    f32 expandedMaxX = mMax.x + radius;
    f32 expandedMaxY = mMax.y + radius;
    f32 expandedMaxZ = mMax.z + radius;
    mMin.x -= radius;
    mMin.y = expandedMinY;
    mMin.z = minZ2 - radius;
    mMax.z = expandedMaxZ;
    mMax.x = expandedMaxX;
    mMax.y = expandedMaxY;
}
