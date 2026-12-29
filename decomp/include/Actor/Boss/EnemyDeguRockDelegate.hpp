#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyDeguRock;

// 0x10 bytes, as far as is known
class EnemyDeguRockDelegate
{
public:
    EnemyDeguRockDelegate() {}
    EnemyDeguRockDelegate(EnemyDeguRock* owner, bool (EnemyDeguRock::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyDeguRock::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006840B8 v00

    EnemyDeguRock* mOwner; // 4
    s32 mFunction[2]; // 8
};
