#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyIronSoldierBase;

// 0x10 bytes, as far as is known
class EnemyIronSoldierDelegate
{
public:
    EnemyIronSoldierDelegate() {}
    EnemyIronSoldierDelegate(EnemyIronSoldierBase* owner, bool (EnemyIronSoldierBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyIronSoldierBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686058 v00

    EnemyIronSoldierBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
