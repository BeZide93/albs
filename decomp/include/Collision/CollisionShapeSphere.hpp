#pragma once

#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// 0x5c bytes, as far as is known
class CollisionShapeSphere : public CollisionShape
{
public:
    CollisionShapeSphere(const sead::Vector3f& position, f32 radius) : CollisionShape(cCollisionShapeType_Sphere), mRadius(radius) { mPosition = position; }
    SEAD_RTTI_OVERRIDE(CollisionShapeSphere, CollisionShape);
    CollisionShapeSphere(); // 00432F74
    virtual void updateBounds(); // 00432F48 v10

    f32 mRadius; // 58
};
