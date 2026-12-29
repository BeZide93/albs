#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyHockBock;

// 0x10 bytes, as far as is known
class EnemyHockBockDelegate
{
public:
    EnemyHockBockDelegate() {}
    EnemyHockBockDelegate(EnemyHockBock* owner, bool (EnemyHockBock::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyHockBock::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006841CC v00

    EnemyHockBock* mOwner; // 4
    s32 mFunction[2]; // 8
};
