#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjKeySmall;

// 0x10 bytes, as far as is known
class ObjKeySmallDelegate
{
public:
    ObjKeySmallDelegate() {}
    ObjKeySmallDelegate(ObjKeySmall* owner, bool (ObjKeySmall::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjKeySmall::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006831A0 v00

    ObjKeySmall* mOwner; // 4
    s32 mFunction[2]; // 8
};
