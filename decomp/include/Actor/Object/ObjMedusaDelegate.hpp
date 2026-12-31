#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjMedusa;

// 0x10 bytes, as far as is known
class ObjMedusaDelegate
{
public:
    ObjMedusaDelegate() {}
    ObjMedusaDelegate(ObjMedusa* owner, bool (ObjMedusa::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjMedusa::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686C90 v00

    ObjMedusa* mOwner; // 4
    s32 mFunction[2]; // 8
};
