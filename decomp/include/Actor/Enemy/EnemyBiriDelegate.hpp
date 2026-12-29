#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyBiriBase;

// 0x10 bytes, as far as is known
class EnemyBiriDelegate
{
public:
    EnemyBiriDelegate() {}
    EnemyBiriDelegate(EnemyBiriBase* owner, bool (EnemyBiriBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyBiriBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683FA4 v00

    EnemyBiriBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
