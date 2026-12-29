#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyGiibo;

// 0x10 bytes, as far as is known
class EnemyGiiboDelegate
{
public:
    EnemyGiiboDelegate() {}
    EnemyGiiboDelegate(EnemyGiibo* owner, bool (EnemyGiibo::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyGiibo::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682790 v00

    EnemyGiibo* mOwner; // 4
    s32 mFunction[2]; // 8
};
