#pragma once

#include "Types.hpp"

class ContactInfo;
class MassRockUnit;

// 0x10 bytes, as far as is known
class MassRockContactDelegate
{
public:
    MassRockContactDelegate() {}
    MassRockContactDelegate(MassRockUnit* owner, bool (MassRockUnit::*function)(ContactInfo*)) : mOwner(owner) { (bool (MassRockUnit::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00687084 v00

    MassRockUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
