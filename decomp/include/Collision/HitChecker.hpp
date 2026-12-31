#pragma once

#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class Actor;
class CollisionShape;
class ContactDelegate;
class ContactInfo;
class HitAttr;
class HitInfo;

// A second shape of an enemy, made from the shape table of its profile, that looks for its own hits.
// 0x5c bytes, as far as is known
class HitChecker : public sead::IDisposer
{
public:
    ~HitChecker(); // 004F7A58
    void setPosition(sead::Vector3f* position, sead::Vector3f* scale); // 004F790C
    bool check(); // 004F7A00
    bool onContact(ContactInfo* contact); // 004F7784

    sead::Vector3f mOffset; // 10
    sead::Vector3f mSize; // 1C
    Actor* mActor; // 28
    CollisionShape* mShape; // 2C
    s32 mLayerMask; // 30
    HitInfo* mHitInfo; // 34
    u8 unk38[0x10];
    ContactDelegate* mDelegate; // 48
    HitAttr* mHitAttr; // 4C
    u8 unk50[0xc];
};
