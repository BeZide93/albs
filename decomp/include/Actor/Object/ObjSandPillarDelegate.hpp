#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjSandPillar;

// 0x10 bytes, as far as is known
class ObjSandPillarDelegate
{
public:
    ObjSandPillarDelegate() {}
    ObjSandPillarDelegate(ObjSandPillar* owner, bool (ObjSandPillar::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjSandPillar::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006847E8 v00

    ObjSandPillar* mOwner; // 4
    s32 mFunction[2]; // 8
};
