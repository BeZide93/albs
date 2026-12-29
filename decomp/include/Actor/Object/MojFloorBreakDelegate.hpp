#pragma once

#include "Types.hpp"

class ContactInfo;
class MojFloorBreakBase;

// 0x10 bytes, as far as is known
class MojFloorBreakDelegate
{
public:
    MojFloorBreakDelegate() {}
    MojFloorBreakDelegate(MojFloorBreakBase* owner, bool (MojFloorBreakBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojFloorBreakBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685928 v00

    MojFloorBreakBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
