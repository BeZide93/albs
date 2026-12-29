#pragma once

#include "Types.hpp"

class ContactInfo;
class MassGrassUnit;

// 0x10 bytes, as far as is known
class MassGrassContactDelegate
{
public:
    MassGrassContactDelegate() {}
    MassGrassContactDelegate(MassGrassUnit* owner, bool (MassGrassUnit::*function)(ContactInfo*)) : mOwner(owner) { (bool (MassGrassUnit::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686DA4 v00

    MassGrassUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
