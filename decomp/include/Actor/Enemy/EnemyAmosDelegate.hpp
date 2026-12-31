#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyAmos;

// 0x10 bytes, as far as is known
class EnemyAmosDelegate
{
public:
    EnemyAmosDelegate() {}
    EnemyAmosDelegate(EnemyAmos* owner, bool (EnemyAmos::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyAmos::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686840 v00

    EnemyAmos* mOwner; // 4
    s32 mFunction[2]; // 8
};
