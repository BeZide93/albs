#pragma once

#include "Actor/Enemy/AttackColliderDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class Collider;
class CollisionShape;
class ContactDelegate;
class ContactInfo;
class EnemyBase;
class GuardContact;

// One more attack of an enemy, made from the shape table of its profile; it notices when something guards it.
// 0x50 bytes, as far as is known
class AttackCollider : public sead::IDisposer
{
public:
    ~AttackCollider(); // 004F70A4
    void disable(); // 004F6DA0
    bool onContact(ContactInfo* contact); // 004F6DB4
    void enableCapsule(sead::Vector3f* start, sead::Vector3f* end, f32 radius); // 004F6DE8
    void setTransform(sead::Vector3f* position, sead::Vector3f* scale, s32 angleY, s32 angleX); // 004F6F14
    void enable(sead::Vector3f* position, sead::Vector3f* scale, s32 angleY, s32 angleX); // 004F707C

    sead::Vector3f mOffset; // 10
    sead::Vector3f mSize; // 1C
    EnemyBase* mOwner; // 28
    Collider* mCollider; // 2C
    CollisionShape* mShape; // 30
    GuardContact* mGuardContact; // 34
    AttackColliderDelegate mDelegate; // 38
    ContactDelegate* mContactDelegate; // 48
    bool mIsGuarded; // 4C
    u8 unk4D[0x3];
};
