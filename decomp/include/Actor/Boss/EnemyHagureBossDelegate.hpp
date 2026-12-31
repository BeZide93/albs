#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyHagureBoss;

// 0x10 bytes, as far as is known
class EnemyHagureBossDelegate
{
public:
    EnemyHagureBossDelegate() {}
    EnemyHagureBossDelegate(EnemyHagureBoss* owner, bool (EnemyHagureBoss::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyHagureBoss::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684EBC v00

    EnemyHagureBoss* mOwner; // 4
    s32 mFunction[2]; // 8
};
