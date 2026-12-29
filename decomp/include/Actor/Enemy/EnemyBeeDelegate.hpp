#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyBee;

// 0x10 bytes, as far as is known
class EnemyBeeDelegate
{
public:
    EnemyBeeDelegate() {}
    EnemyBeeDelegate(EnemyBee* owner, bool (EnemyBee::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyBee::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686674 v00

    EnemyBee* mOwner; // 4
    s32 mFunction[2]; // 8
};
