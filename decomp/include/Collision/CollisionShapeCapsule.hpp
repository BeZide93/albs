#pragma once

#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// 0x74 bytes, as far as is known
class CollisionShapeCapsule : public CollisionShape
{
public:
    CollisionShapeCapsule() : CollisionShape(cCollisionShapeType_Capsule), mStart(sead::Vector3f::zero), mEnd(sead::Vector3f::ex), mRadius(0.0f) {}
    SEAD_RTTI_OVERRIDE(CollisionShapeCapsule, CollisionShape);
    virtual void updateBounds(); // 00433020 v10

    sead::Vector3f mStart; // 58
    sead::Vector3f mEnd; // 64
    f32 mRadius; // 70
};
