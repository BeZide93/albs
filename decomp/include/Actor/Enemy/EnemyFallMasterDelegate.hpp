#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyFallMaster;

// 0x10 bytes, as far as is known
class EnemyFallMasterDelegate
{
public:
    EnemyFallMasterDelegate() {}
    EnemyFallMasterDelegate(EnemyFallMaster* owner, bool (EnemyFallMaster::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyFallMaster::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684E60 v00

    EnemyFallMaster* mOwner; // 4
    s32 mFunction[2]; // 8
};
