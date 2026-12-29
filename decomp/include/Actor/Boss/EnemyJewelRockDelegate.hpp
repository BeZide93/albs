#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyJewelRock;

// 0x10 bytes, as far as is known
class EnemyJewelRockDelegate
{
public:
    EnemyJewelRockDelegate() {}
    EnemyJewelRockDelegate(EnemyJewelRock* owner, bool (EnemyJewelRock::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyJewelRock::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684A6C v00

    EnemyJewelRock* mOwner; // 4
    s32 mFunction[2]; // 8
};
