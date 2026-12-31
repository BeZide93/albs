#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyBase;

// 0x10 bytes, as far as is known
class EnemyBaseDelegate
{
public:
    EnemyBaseDelegate() {}
    EnemyBaseDelegate(EnemyBase* owner, bool (EnemyBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068689C v00

    EnemyBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
