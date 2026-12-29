#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyJellyGiibo;

// 0x10 bytes, as far as is known
class EnemyJellyGiiboDelegate
{
public:
    EnemyJellyGiiboDelegate() {}
    EnemyJellyGiiboDelegate(EnemyJellyGiibo* owner, bool (EnemyJellyGiibo::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyJellyGiibo::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684F18 v00

    EnemyJellyGiibo* mOwner; // 4
    s32 mFunction[2]; // 8
};
