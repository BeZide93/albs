#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjGoroIwa;

// 0x10 bytes, as far as is known
class ObjGoroIwaDelegate
{
public:
    ObjGoroIwaDelegate() {}
    ObjGoroIwaDelegate(ObjGoroIwa* owner, bool (ObjGoroIwa::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjGoroIwa::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682B28 v00

    ObjGoroIwa* mOwner; // 4
    s32 mFunction[2]; // 8
};
