#pragma once

#include "Collision/LineHitDelegate.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ContactDelegate;
class ContactInfo;

// Takes the contacts of a line and keeps the one nearest to its start.
// 0x40 bytes, as far as is known
class LineHitFinder
{
public:
    bool onContact(ContactInfo* contact); // 002E7274

    LineHitDelegate mDelegate; // 0
    ContactDelegate* mFilter; // 10
    sead::Vector3f mStart; // 14
    sead::Vector3f mPosition; // 20
    sead::Vector3f mNormal; // 2C
    s32 mActorId; // 38
    bool mHasHit; // 3C
    bool mIgnoresWireNet; // 3D
    u8 unk3E[0x2];
};
