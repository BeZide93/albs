#pragma once

#include "Collision/CollisionShape.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// An upright cylinder: mSize is its diameter and its height.
// 0x6c bytes, as far as is known
class CollisionShapeCylinder : public CollisionShape
{
public:
    SEAD_RTTI_OVERRIDE(CollisionShapeCylinder, CollisionShape);
    CollisionShapeCylinder(); // 004336CC
    virtual void updateBounds(); // 00433694 v10

    sead::Vector3f mSize; // 58
    f32 mRadius; // 64
    f32 mHalfHeight; // 68
};
