#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyKnuckleMaster;

// 0x10 bytes, as far as is known
class EnemyKnuckleMasterDelegate
{
public:
    EnemyKnuckleMasterDelegate() {}
    EnemyKnuckleMasterDelegate(EnemyKnuckleMaster* owner, bool (EnemyKnuckleMaster::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyKnuckleMaster::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685C64 v00

    EnemyKnuckleMaster* mOwner; // 4
    s32 mFunction[2]; // 8
};
