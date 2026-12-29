#pragma once

#include "Types.hpp"

class ContactInfo;
class MojBeamos;

// 0x10 bytes, as far as is known
class MojBeamosDelegate
{
public:
    MojBeamosDelegate() {}
    MojBeamosDelegate(MojBeamos* owner, bool (MojBeamos::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojBeamos::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686A68 v00

    MojBeamos* mOwner; // 4
    s32 mFunction[2]; // 8
};
