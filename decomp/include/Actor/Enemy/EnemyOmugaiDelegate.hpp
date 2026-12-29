#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyOmugai;

// 0x10 bytes, as far as is known
class EnemyOmugaiDelegate
{
public:
    EnemyOmugaiDelegate() {}
    EnemyOmugaiDelegate(EnemyOmugai* owner, bool (EnemyOmugai::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyOmugai::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682E08 v00

    EnemyOmugai* mOwner; // 4
    s32 mFunction[2]; // 8
};
