#pragma once

#include "Collision/CollisionShape.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// Only the type that sead::DynamicCast knows CollisionShapeOrientedBox by.
// 0x58 bytes, as far as is known
class CollisionShapeOrientedBoxType : public CollisionShape
{
public:
    CollisionShapeOrientedBoxType(const s32& type) : CollisionShape(type) {}
    SEAD_RTTI_OVERRIDE(CollisionShapeOrientedBoxType, CollisionShape);
    virtual void updateBounds() {} // never called: not in the game, v10
};
