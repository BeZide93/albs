#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjLynelFire;

// 0x10 bytes, as far as is known
class ObjLynelFireDelegate
{
public:
    ObjLynelFireDelegate() {}
    ObjLynelFireDelegate(ObjLynelFire* owner, bool (ObjLynelFire::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjLynelFire::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683CC4 v00

    ObjLynelFire* mOwner; // 4
    s32 mFunction[2]; // 8
};
