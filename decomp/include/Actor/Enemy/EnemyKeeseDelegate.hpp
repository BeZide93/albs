#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyKeese;

// 0x10 bytes, as far as is known
class EnemyKeeseDelegate
{
public:
    EnemyKeeseDelegate() {}
    EnemyKeeseDelegate(EnemyKeese* owner, bool (EnemyKeese::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyKeese::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006827EC v00

    EnemyKeese* mOwner; // 4
    s32 mFunction[2]; // 8
};
