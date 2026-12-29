#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjWinder;

// 0x10 bytes, as far as is known
class ObjWinderDelegate
{
public:
    ObjWinderDelegate() {}
    ObjWinderDelegate(ObjWinder* owner, bool (ObjWinder::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjWinder::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686CEC v00

    ObjWinder* mOwner; // 4
    s32 mFunction[2]; // 8
};
