#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyKyameron;

// 0x10 bytes, as far as is known
class EnemyKyameronDelegate
{
public:
    EnemyKyameronDelegate() {}
    EnemyKyameronDelegate(EnemyKyameron* owner, bool (EnemyKyameron::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyKyameron::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684228 v00

    EnemyKyameron* mOwner; // 4
    s32 mFunction[2]; // 8
};
