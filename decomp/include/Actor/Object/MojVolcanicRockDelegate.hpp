#pragma once

#include "Types.hpp"

class ContactInfo;
class MojVolcanicRock;

// 0x10 bytes, as far as is known
class MojVolcanicRockDelegate
{
public:
    MojVolcanicRockDelegate() {}
    MojVolcanicRockDelegate(MojVolcanicRock* owner, bool (MojVolcanicRock::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojVolcanicRock::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068519C v00

    MojVolcanicRock* mOwner; // 4
    s32 mFunction[2]; // 8
};
