#pragma once

#include "Collision/ContactListenerDelegate.hpp"
#include "Collision/Material.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ContactInfo;

// Finds out whether something is in the way of a sphere that moves along a line.
// 0x34 bytes, as far as is known
class PlayerPathCheck
{
public:
    PlayerPathCheck() {}
    PlayerPathCheck(s32 ownerId, bool ignoresLedges, bool isFloorOnly, f32 radius); // 00377220
    PlayerPathCheck(s32 angle); // 00377288
    virtual bool onContact(ContactInfo* contact); // 0037709C v00
    bool check(sead::Vector3f* start, sead::Vector3f* end); // 00376DF8

    ContactListenerDelegate mContactDelegate; // 4
    s32 mOwnerId; // 14
    f32 mRadius; // 18
    Material mMaterial; // 1C
    u8 unk1D[0x1];
    u16 mAttribute; // 1E
    sead::Vector3f mNormal; // 20
    s32 mAngle; // 2C
    bool mIgnoresLedges; // 30
    bool mIsFloorOnly; // 31
    bool mIsAngleChecked; // 32
    u8 unk33[0x1];
};
