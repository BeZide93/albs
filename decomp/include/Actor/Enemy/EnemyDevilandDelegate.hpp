#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyDeviland;

// 0x10 bytes, as far as is known
class EnemyDevilandDelegate
{
public:
    EnemyDevilandDelegate() {}
    EnemyDevilandDelegate(EnemyDeviland* owner, bool (EnemyDeviland::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyDeviland::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684114 v00

    EnemyDeviland* mOwner; // 4
    s32 mFunction[2]; // 8
};
