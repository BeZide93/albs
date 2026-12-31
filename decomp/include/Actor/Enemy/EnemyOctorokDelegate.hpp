#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyOctorok;

// 0x10 bytes, as far as is known
class EnemyOctorokDelegate
{
public:
    EnemyOctorokDelegate() {}
    EnemyOctorokDelegate(EnemyOctorok* owner, bool (EnemyOctorok::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyOctorok::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683594 v00

    EnemyOctorok* mOwner; // 4
    s32 mFunction[2]; // 8
};
