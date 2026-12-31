#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjRock;

// 0x10 bytes, as far as is known
class ObjRockDelegate
{
public:
    ObjRockDelegate() {}
    ObjRockDelegate(ObjRock* owner, bool (ObjRock::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjRock::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686618 v00

    ObjRock* mOwner; // 4
    s32 mFunction[2]; // 8
};
