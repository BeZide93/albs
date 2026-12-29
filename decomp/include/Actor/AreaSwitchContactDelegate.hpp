#pragma once

#include "Types.hpp"

class AreaSwitchBase;
class ContactInfo;

// 0x10 bytes, as far as is known
class AreaSwitchContactDelegate
{
public:
    AreaSwitchContactDelegate() {}
    AreaSwitchContactDelegate(AreaSwitchBase* owner, bool (AreaSwitchBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (AreaSwitchBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006849B4 v00

    AreaSwitchBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
