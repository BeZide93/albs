#pragma once

#include "Collision/CollisionShapeOrientedBoxType.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x88 bytes, as far as is known
class CollisionShapeOrientedBox : public CollisionShapeOrientedBoxType
{
public:
    CollisionShapeOrientedBox() : CollisionShapeOrientedBoxType(cCollisionShapeType_Box) {}
    SEAD_RTTI_OVERRIDE(CollisionShapeOrientedBox, CollisionShapeOrientedBoxType);
    virtual void updateBounds(); // 004364B0 v10

    sead::Vector3f mSize; // 58
    sead::Matrix33f mRotation; // 64
};
