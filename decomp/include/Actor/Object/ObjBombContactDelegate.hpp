#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjBombBase;

// 0x10 bytes, as far as is known
class ObjBombContactDelegate
{
public:
    ObjBombContactDelegate() {}
    ObjBombContactDelegate(ObjBombBase* owner, bool (ObjBombBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjBombBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683030 v00

    ObjBombBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
