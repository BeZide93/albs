#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyTainonBase;

// 0x10 bytes, as far as is known
class EnemyTainonDelegate
{
public:
    EnemyTainonDelegate() {}
    EnemyTainonDelegate(EnemyTainonBase* owner, bool (EnemyTainonBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyTainonBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068502C v00

    EnemyTainonBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
