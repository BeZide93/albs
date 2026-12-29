#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CollisionShape;
class ContactDelegate;
class HitAttr;

// What a collision check looks for: a shape, whose it is, whom it may hit and whom to tell.
// 0x24 bytes, as far as is known
class HitQuery
{
public:
    sead::Vector3f* mCorrection; // 0
    ContactDelegate* mContactDelegate; // 4
    ContactDelegate* mFilterDelegate; // 8
    s32 mOwnerId; // C
    s16 mRoom; // 10
    u8 unk12[0x2];
    s32 mCodeMask; // 14
    HitAttr* mHitAttr; // 18
    CollisionShape* mShape; // 1C
    u8 unk20; // 20
    u8 unk21[0x3];
};
