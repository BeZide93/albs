#pragma once

#include "Types.hpp"

class ContactInfo;
class MassFire;

// 0x10 bytes, as far as is known
class MassFireContactDelegate
{
public:
    MassFireContactDelegate() {}
    MassFireContactDelegate(MassFire* owner, bool (MassFire::*function)(ContactInfo*)) : mOwner(owner) { (bool (MassFire::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006866D0 v00

    MassFire* mOwner; // 4
    s32 mFunction[2]; // 8
};
