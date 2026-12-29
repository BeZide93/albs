#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjFirePillar;

// 0x10 bytes, as far as is known
class ObjFirePillarDelegate
{
public:
    ObjFirePillarDelegate() {}
    ObjFirePillarDelegate(ObjFirePillar* owner, bool (ObjFirePillar::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjFirePillar::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684730 v00

    ObjFirePillar* mOwner; // 4
    s32 mFunction[2]; // 8
};
