#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyGibdo;

// 0x10 bytes, as far as is known
class EnemyGibdoDelegate
{
public:
    EnemyGibdoDelegate() {}
    EnemyGibdoDelegate(EnemyGibdo* owner, bool (EnemyGibdo::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyGibdo::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682734 v00

    EnemyGibdo* mOwner; // 4
    s32 mFunction[2]; // 8
};
