#pragma once

#include "Types.hpp"

// Whom a collider or a check touches and how.
// 0x38 bytes, as far as is known
class HitAttr
{
public:
    HitAttr(); // 003A117C

    u16 mAttack; // 0
    u16 mLife; // 2
    u16 mLayer; // 4
    s16 mDamage; // 6
    s16 mDamageAttr; // 8
    s16 mWeapon; // A
    s16 mDropTable; // C
    s16 mDamages[18]; // E
    u8 unk32[0x2];
    s32 mIsValid; // 34
};
