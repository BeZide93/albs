#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjTriForceBrave;

// 0x10 bytes, as far as is known
class ObjTriForceBraveDelegate
{
public:
    ObjTriForceBraveDelegate() {}
    ObjTriForceBraveDelegate(ObjTriForceBrave* owner, bool (ObjTriForceBrave::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjTriForceBrave::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685700 v00

    ObjTriForceBrave* mOwner; // 4
    s32 mFunction[2]; // 8
};
