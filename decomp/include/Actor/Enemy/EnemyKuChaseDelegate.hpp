#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyKuChase;

// 0x10 bytes, as far as is known
class EnemyKuChaseDelegate
{
public:
    EnemyKuChaseDelegate() {}
    EnemyKuChaseDelegate(EnemyKuChase* owner, bool (EnemyKuChase::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyKuChase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683538 v00

    EnemyKuChase* mOwner; // 4
    s32 mFunction[2]; // 8
};
