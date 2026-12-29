#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyPopo;

// 0x10 bytes, as far as is known
class EnemyPopoDelegate
{
public:
    EnemyPopoDelegate() {}
    EnemyPopoDelegate(EnemyPopo* owner, bool (EnemyPopo::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyPopo::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006868F8 v00

    EnemyPopo* mOwner; // 4
    s32 mFunction[2]; // 8
};
