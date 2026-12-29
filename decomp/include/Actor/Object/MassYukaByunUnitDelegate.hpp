#pragma once

#include "Types.hpp"

class ContactInfo;
class MassYukaByunUnit;

// 0x10 bytes, as far as is known
class MassYukaByunUnitDelegate
{
public:
    MassYukaByunUnitDelegate() {}
    MassYukaByunUnitDelegate(MassYukaByunUnit* owner, bool (MassYukaByunUnit::*function)(ContactInfo*)) : mOwner(owner) { (bool (MassYukaByunUnit::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686EB8 v00

    MassYukaByunUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
