#include "Collision/CollisionShapePoint.hpp"

#include "Types.hpp"

void CollisionShapePoint::updateBounds()
{
    f32 minZ = mPosition.z - 0.01f;
    mMin.x = mPosition.x - 0.01f;
    mMin.y = -1000.0f;
    mMin.z = minZ;
    f32 maxZ = mPosition.z + 0.01f;
    mMax.x = mPosition.x + 0.01f;
    mMax.y = 1000.0f;
    mMax.z = maxZ;
}
