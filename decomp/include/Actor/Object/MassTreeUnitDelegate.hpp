#pragma once

#include "Types.hpp"

class ContactInfo;
class MassTreeUnit;

// 0x10 bytes, as far as is known
class MassTreeUnitDelegate
{
public:
    MassTreeUnitDelegate() {}
    MassTreeUnitDelegate(MassTreeUnit* owner, bool (MassTreeUnit::*function)(ContactInfo*)) : mOwner(owner) { (bool (MassTreeUnit::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006870E0 v00

    MassTreeUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
