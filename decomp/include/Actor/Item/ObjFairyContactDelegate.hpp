#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjFairy;

// 0x10 bytes, as far as is known
class ObjFairyContactDelegate
{
public:
    ObjFairyContactDelegate() {}
    ObjFairyContactDelegate(ObjFairy* owner, bool (ObjFairy::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjFairy::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006867E4 v00

    ObjFairy* mOwner; // 4
    s32 mFunction[2]; // 8
};
