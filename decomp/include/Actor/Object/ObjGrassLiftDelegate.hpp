#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjGrassLift;

// 0x10 bytes, as far as is known
class ObjGrassLiftDelegate
{
public:
    ObjGrassLiftDelegate() {}
    ObjGrassLiftDelegate(ObjGrassLift* owner, bool (ObjGrassLift::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjGrassLift::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683BB0 v00

    ObjGrassLift* mOwner; // 4
    s32 mFunction[2]; // 8
};
