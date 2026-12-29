#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyKuLand;

// 0x10 bytes, as far as is known
class EnemyKuLandDelegate
{
public:
    EnemyKuLandDelegate() {}
    EnemyKuLandDelegate(EnemyKuLand* owner, bool (EnemyKuLand::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyKuLand::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682D50 v00

    EnemyKuLand* mOwner; // 4
    s32 mFunction[2]; // 8
};
