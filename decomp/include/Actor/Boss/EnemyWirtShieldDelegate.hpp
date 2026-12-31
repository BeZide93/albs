#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyWirtShield;

// 0x10 bytes, as far as is known
class EnemyWirtShieldDelegate
{
public:
    EnemyWirtShieldDelegate() {}
    EnemyWirtShieldDelegate(EnemyWirtShield* owner, bool (EnemyWirtShield::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyWirtShield::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685088 v00

    EnemyWirtShield* mOwner; // 4
    s32 mFunction[2]; // 8
};
