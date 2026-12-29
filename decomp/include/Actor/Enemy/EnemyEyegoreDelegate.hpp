#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyEyegore;

// 0x10 bytes, as far as is known
class EnemyEyegoreDelegate
{
public:
    EnemyEyegoreDelegate() {}
    EnemyEyegoreDelegate(EnemyEyegore* owner, bool (EnemyEyegore::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyEyegore::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006833C8 v00

    EnemyEyegore* mOwner; // 4
    s32 mFunction[2]; // 8
};
