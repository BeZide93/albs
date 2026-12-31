#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemySandBoss;

// 0x10 bytes, as far as is known
class EnemySandBossDelegate
{
public:
    EnemySandBossDelegate() {}
    EnemySandBossDelegate(EnemySandBoss* owner, bool (EnemySandBoss::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemySandBoss::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006842E0 v00

    EnemySandBoss* mOwner; // 4
    s32 mFunction[2]; // 8
};
