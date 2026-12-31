#pragma once

#include "Types.hpp"

class AttackCollider;
class ContactInfo;

// 0x10 bytes, as far as is known
class AttackColliderDelegate
{
public:
    AttackColliderDelegate() {}
    AttackColliderDelegate(AttackCollider* owner, bool (AttackCollider::*function)(ContactInfo*)) : mOwner(owner) { (bool (AttackCollider::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068713C v00

    AttackCollider* mOwner; // 4
    s32 mFunction[2]; // 8
};
