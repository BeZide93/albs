#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyTail;

// 0x10 bytes, as far as is known
class EnemyTailDelegate
{
public:
    EnemyTailDelegate() {}
    EnemyTailDelegate(EnemyTail* owner, bool (EnemyTail::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyTail::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006869B0 v00

    EnemyTail* mOwner; // 4
    s32 mFunction[2]; // 8
};
