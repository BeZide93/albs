#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjIceRod;

// 0x10 bytes, as far as is known
class ObjIceRodDelegate
{
public:
    ObjIceRodDelegate() {}
    ObjIceRodDelegate(ObjIceRod* owner, bool (ObjIceRod::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjIceRod::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686B7C v00

    ObjIceRod* mOwner; // 4
    s32 mFunction[2]; // 8
};
