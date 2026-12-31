#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Types.hpp"

void CollisionShapeCylinder::updateBounds()
{
    f32 diameter = mSize.x;
    f32 height = mSize.y;
    mRadius = diameter * 0.5f;
    mHalfHeight = height * 0.5f;
    ((sead::BoundBox3f*)&mMin)->setAround(&mPosition, diameter, height, diameter);
}

CollisionShapeCylinder::CollisionShapeCylinder()
{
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
    mType = cCollisionShapeType_Cylinder;
    mRadius = 1.0f;
    mHalfHeight = 1.0f;
}
