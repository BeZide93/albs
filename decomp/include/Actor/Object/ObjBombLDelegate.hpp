#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjBombL;

// 0x10 bytes, as far as is known
class ObjBombLDelegate
{
public:
    ObjBombLDelegate() {}
    ObjBombLDelegate(ObjBombL* owner, bool (ObjBombL::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjBombL::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686788 v00

    ObjBombL* mOwner; // 4
    s32 mFunction[2]; // 8
};
