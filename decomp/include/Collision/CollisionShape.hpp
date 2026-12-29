#pragma once

#include "Collision/CollisionShapeType.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// 0x58 bytes
class CollisionShape
{
public:
    CollisionShape() {}
    SEAD_RTTI_BASE(CollisionShape);
    CollisionShape(const s32& type); // 00435B54
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void updateBounds() = 0; // v10
    void update(); // 004356B4
    void setTransform(sead::Vector3f* size, sead::Matrix34f* matrix, sead::Vector3f* position); // 006824D4

    sead::Vector3f mPosition; // 4
    sead::Vector3f mPrevPosition; // 10
    sead::Vector3f mLastPosition; // 1C
    u16 mAttribute; // 28
    u8 unk2A[0x2];
    s32 mFlags; // 2C
    bool mIsPlaced; // 30
    u8 unk31[0x3];
    sead::Vector3f mMin; // 34
    sead::Vector3f mMax; // 40
    s32 unk4C; // 4C
    s32 unk50; // 50
    CollisionShapeType mType; // 54
    u8 unk56[0x2];
};
