#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyGueldMan;

// 0x10 bytes, as far as is known
class EnemyGueldManDelegate
{
public:
    EnemyGueldManDelegate() {}
    EnemyGueldManDelegate(EnemyGueldMan* owner, bool (EnemyGueldMan::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyGueldMan::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684170 v00

    EnemyGueldMan* mOwner; // 4
    s32 mFunction[2]; // 8
};
