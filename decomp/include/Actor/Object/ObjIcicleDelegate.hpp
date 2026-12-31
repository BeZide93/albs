#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjIcicle;

// 0x10 bytes, as far as is known
class ObjIcicleDelegate
{
public:
    ObjIcicleDelegate() {}
    ObjIcicleDelegate(ObjIcicle* owner, bool (ObjIcicle::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjIcicle::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686BD8 v00

    ObjIcicle* mOwner; // 4
    s32 mFunction[2]; // 8
};
