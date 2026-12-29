#pragma once

#include "Collision/HitKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class HitAttr;

// The part of a HitAttr that a collider keeps.
// 0x18 bytes, as far as is known
class ColliderAttr
{
public:
    void set(HitAttr* hitAttr); // 00435BE8

    u8 mLayer; // 0
    HitKind mHitKind; // 1
    s8 mDamageKind; // 2
    u8 mElement; // 3
    sead::Vector3f mAttackDirection; // 4
    u16 mDamage; // 10
    u16 unk12; // 12
    f32 unk14; // 14
};

extern s32 sEnemyStalTurnSpeed;
