#pragma once

#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// 0x58 bytes, as far as is known
class CollisionShapePoint : public CollisionShape
{
public:
    CollisionShapePoint(const s32& type) : CollisionShape(type) {}
    CollisionShapePoint() : CollisionShape(cCollisionShapeType_Point) {}
    SEAD_RTTI_OVERRIDE(CollisionShapePoint, CollisionShape);
    virtual void updateBounds(); // 0043244C v10

};
