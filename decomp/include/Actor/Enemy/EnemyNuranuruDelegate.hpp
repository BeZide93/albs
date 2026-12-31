#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyNuranuru;

// 0x10 bytes, as far as is known
class EnemyNuranuruDelegate
{
public:
    EnemyNuranuruDelegate() {}
    EnemyNuranuruDelegate(EnemyNuranuru* owner, bool (EnemyNuranuru::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyNuranuru::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684284 v00

    EnemyNuranuru* mOwner; // 4
    s32 mFunction[2]; // 8
};
