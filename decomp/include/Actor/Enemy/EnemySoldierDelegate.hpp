#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemySoldier;

// 0x10 bytes, as far as is known
class EnemySoldierDelegate
{
public:
    EnemySoldierDelegate() {}
    EnemySoldierDelegate(EnemySoldier* owner, bool (EnemySoldier::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemySoldier::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006836A8 v00

    EnemySoldier* mOwner; // 4
    s32 mFunction[2]; // 8
};
