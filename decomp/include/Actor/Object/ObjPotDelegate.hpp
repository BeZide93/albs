#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjPot;

// 0x10 bytes, as far as is known
class ObjPotDelegate
{
public:
    ObjPotDelegate() {}
    ObjPotDelegate(ObjPot* owner, bool (ObjPot::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjPot::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686560 v00

    ObjPot* mOwner; // 4
    s32 mFunction[2]; // 8
};
