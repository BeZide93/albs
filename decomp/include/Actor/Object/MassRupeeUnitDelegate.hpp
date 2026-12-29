#pragma once

#include "Types.hpp"

class ContactInfo;
class MassRupeeUnit;

// 0x10 bytes, as far as is known
class MassRupeeUnitDelegate
{
public:
    MassRupeeUnitDelegate() {}
    MassRupeeUnitDelegate(MassRupeeUnit* owner, bool (MassRupeeUnit::*function)(ContactInfo*)) : mOwner(owner) { (bool (MassRupeeUnit::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006871F4 v00

    MassRupeeUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
