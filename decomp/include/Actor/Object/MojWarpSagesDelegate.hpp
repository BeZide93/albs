#pragma once

#include "Types.hpp"

class ContactInfo;
class MojWarpSages;

// 0x10 bytes, as far as is known
class MojWarpSagesDelegate
{
public:
    MojWarpSagesDelegate() {}
    MojWarpSagesDelegate(MojWarpSages* owner, bool (MojWarpSages::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojWarpSages::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683AF8 v00

    MojWarpSages* mOwner; // 4
    s32 mFunction[2]; // 8
};
