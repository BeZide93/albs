#pragma once

#include "Collision/Material.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ContactInfo;

// The ground under the player, the contact with the greatest depth counts; flags: 1 slope, 2 slope of a wall, 4 floor, 8 flat.
// 0x24 bytes, as far as is known
class GroundContact
{
public:
    void add(ContactInfo* contact, bool isFromWall); // 0038ADC0
    void reset(); // 0038AF14
    s32 getSlopeAngle(); // 0055B350

    u8 mFlags; // 0
    u8 mKind; // 1
    u8 unk2[0x2];
    s32 mCodes; // 4
    sead::Vector3f mNormal; // 8
    s32 mActorId; // 14
    Material mMaterial; // 18
    u8 unk19[0x3];
    f32 mDepth; // 1C
    bool mIsFromWall; // 20
    u8 unk21[0x3];
};
