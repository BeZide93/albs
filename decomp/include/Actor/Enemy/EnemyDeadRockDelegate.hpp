#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyDeadRock;

// 0x10 bytes, as far as is known
class EnemyDeadRockDelegate
{
public:
    EnemyDeadRockDelegate() {}
    EnemyDeadRockDelegate(EnemyDeadRock* owner, bool (EnemyDeadRock::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyDeadRock::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068405C v00

    EnemyDeadRock* mOwner; // 4
    s32 mFunction[2]; // 8
};
