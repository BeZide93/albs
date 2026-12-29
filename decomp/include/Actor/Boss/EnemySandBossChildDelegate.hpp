#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemySandBossChild;

// 0x10 bytes, as far as is known
class EnemySandBossChildDelegate
{
public:
    EnemySandBossChildDelegate() {}
    EnemySandBossChildDelegate(EnemySandBossChild* owner, bool (EnemySandBossChild::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemySandBossChild::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685CC0 v00

    EnemySandBossChild* mOwner; // 4
    s32 mFunction[2]; // 8
};
