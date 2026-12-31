#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemySoldierStateBase;

// 0x10 bytes, as far as is known
class EnemySoldierStateBaseDelegate
{
public:
    EnemySoldierStateBaseDelegate() {}
    EnemySoldierStateBaseDelegate(EnemySoldierStateBase* owner, bool (EnemySoldierStateBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemySoldierStateBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068616C v00

    EnemySoldierStateBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
