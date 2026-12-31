#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyShooterStateBase;

// 0x10 bytes, as far as is known
class EnemyShooterStateBaseDelegate
{
public:
    EnemyShooterStateBaseDelegate() {}
    EnemyShooterStateBaseDelegate(EnemyShooterStateBase* owner, bool (EnemyShooterStateBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyShooterStateBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686110 v00

    EnemyShooterStateBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
