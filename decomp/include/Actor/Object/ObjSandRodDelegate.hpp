#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjSandRod;

// 0x10 bytes, as far as is known
class ObjSandRodDelegate
{
public:
    ObjSandRodDelegate() {}
    ObjSandRodDelegate(ObjSandRod* owner, bool (ObjSandRod::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjSandRod::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682BE0 v00

    ObjSandRod* mOwner; // 4
    s32 mFunction[2]; // 8
};
