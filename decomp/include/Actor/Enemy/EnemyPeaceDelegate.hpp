#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyPeaceBase;

// 0x10 bytes, as far as is known
class EnemyPeaceDelegate
{
public:
    EnemyPeaceDelegate() {}
    EnemyPeaceDelegate(EnemyPeaceBase* owner, bool (EnemyPeaceBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyPeaceBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684AC8 v00

    EnemyPeaceBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
