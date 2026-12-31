#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjBoomerangBase;

// 0x10 bytes, as far as is known
class ObjBoomerangBaseDelegate
{
public:
    ObjBoomerangBaseDelegate() {}
    ObjBoomerangBaseDelegate(ObjBoomerangBase* owner, bool (ObjBoomerangBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjBoomerangBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685648 v00

    ObjBoomerangBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
