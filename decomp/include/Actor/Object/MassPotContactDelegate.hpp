#pragma once

#include "Types.hpp"

class ContactInfo;
class MassPotUnit;

// 0x10 bytes, as far as is known
class MassPotContactDelegate
{
public:
    MassPotContactDelegate() {}
    MassPotContactDelegate(MassPotUnit* owner, bool (MassPotUnit::*function)(ContactInfo*)) : mOwner(owner) { (bool (MassPotUnit::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00687028 v00

    MassPotUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
