#include "Collision/CollisionShapePlane.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Types.hpp"

void CollisionShapePlane::updateBounds()
{
    mMin.x = 3.40282347e38f;
    mMin.y = 3.40282347e38f;
    mMin.z = 3.40282347e38f;
    mMax.x = -3.40282347e38f;
    mMax.y = -3.40282347e38f;
    mMax.z = -3.40282347e38f;
}

CollisionShapePlane::CollisionShapePlane(Plane* plane)
{
    f32 y = plane->mNormal.y;
    f32 z = plane->mNormal.z;
    f32 distance = plane->mDistance;
    mNormal.x = plane->mNormal.x;
    mNormal.y = y;
    mNormal.z = z;
    mDistance = distance;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mPrevPosition.x = 0.0f;
    mPrevPosition.y = 0.0f;
    mPrevPosition.z = 0.0f;
    mLastPosition.x = 0.0f;
    mLastPosition.y = 0.0f;
    mLastPosition.z = 0.0f;
    mAttribute = 0;
    mFlags = 0;
    mIsPlaced = false;
    mMin.x = 3.40282347e38f;
    mMin.y = 3.40282347e38f;
    mMin.z = 3.40282347e38f;
    mMax.x = -3.40282347e38f;
    mMax.y = -3.40282347e38f;
    mMax.z = -3.40282347e38f;
    unk4C = 0;
    unk50 = 0;
    mType = cCollisionShapeType_Plane;
}
