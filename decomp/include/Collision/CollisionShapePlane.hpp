#pragma once

#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Plane;

// 0x68 bytes, as far as is known
class CollisionShapePlane : public CollisionShape
{
public:
    CollisionShapePlane() : CollisionShape(cCollisionShapeType_Plane), mNormal(sead::Vector3f::ex), mDistance(0.0f) {}
    SEAD_RTTI_OVERRIDE(CollisionShapePlane, CollisionShape);
    CollisionShapePlane(Plane* plane); // 004323A0
    virtual void updateBounds(); // 00432374 v10

    sead::Vector3f mNormal; // 58
    f32 mDistance; // 64
};
