#pragma once

#include "Types.hpp"

class ContactInfo;
class MojCubeBreak;

// 0x10 bytes, as far as is known
class MojCubeBreakDelegate
{
public:
    MojCubeBreakDelegate() {}
    MojCubeBreakDelegate(MojCubeBreak* owner, bool (MojCubeBreak::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojCubeBreak::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006838D0 v00

    MojCubeBreak* mOwner; // 4
    s32 mFunction[2]; // 8
};
