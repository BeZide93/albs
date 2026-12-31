#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class ContactDelegate;
class HitAttr;

// What a HitQuery and a SweepQuery have in common.
// 0x1c bytes, as far as is known
class ContactQuery
{
public:
    ContactQuery(); // 004331A0

    sead::Vector3f* mCorrection; // 0
    ContactDelegate* mContactDelegate; // 4
    ContactDelegate* mFilterDelegate; // 8
    s32 mOwnerId; // C
    s16 mRoom; // 10
    u8 unk12[0x2];
    s32 mCodeMask; // 14
    HitAttr* mHitAttr; // 18
};
