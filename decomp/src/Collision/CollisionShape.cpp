#include "Collision/CollisionShape.hpp"

#include "Collision/CollisionShapeType.hpp"
#include "Types.hpp"

CollisionShape::CollisionShape(const s32& type)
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
    mType = (CollisionShapeType)*&type;
}
