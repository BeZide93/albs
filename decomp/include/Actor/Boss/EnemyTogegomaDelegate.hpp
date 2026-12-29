#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyTogegoma;

// 0x10 bytes, as far as is known
class EnemyTogegomaDelegate
{
public:
    EnemyTogegomaDelegate() {}
    EnemyTogegomaDelegate(EnemyTogegoma* owner, bool (EnemyTogegoma::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyTogegoma::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684398 v00

    EnemyTogegoma* mOwner; // 4
    s32 mFunction[2]; // 8
};
