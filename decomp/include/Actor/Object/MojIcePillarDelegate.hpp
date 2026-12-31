#pragma once

#include "Types.hpp"

class ContactInfo;
class MojIcePillar;

// 0x10 bytes, as far as is known
class MojIcePillarDelegate
{
public:
    MojIcePillarDelegate() {}
    MojIcePillarDelegate(MojIcePillar* owner, bool (MojIcePillar::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojIcePillar::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068392C v00

    MojIcePillar* mOwner; // 4
    s32 mFunction[2]; // 8
};
