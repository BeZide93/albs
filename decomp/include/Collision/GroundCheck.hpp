#pragma once

#include "Types.hpp"

class ContactInfo;

// Takes the contacts of a line downward, and remembers what the highest ground is made of.
// 0x20 bytes, as far as is known
class GroundCheck
{
public:
    virtual bool invoke(ContactInfo* contact); // 00686F14 v00
    bool onContact(ContactInfo* contact); // 0042A124

    GroundCheck* mOwner; // 4
    s32 mFunction[2]; // 8
    f32 mGroundHeight; // 10
    f32 mHeight; // 14
    u16 mAttribute; // 18
    bool mIsObject; // 1A
    bool mIsValley; // 1B
    bool mTouchesValley; // 1C
    u8 unk1D[0x3];
};
