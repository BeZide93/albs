#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyShooter;

// 0x10 bytes, as far as is known
class EnemyShooterDelegate
{
public:
    EnemyShooterDelegate() {}
    EnemyShooterDelegate(EnemyShooter* owner, bool (EnemyShooter::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyShooter::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068364C v00

    EnemyShooter* mOwner; // 4
    s32 mFunction[2]; // 8
};
