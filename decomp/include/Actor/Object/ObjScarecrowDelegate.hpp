#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjScarecrow;

// 0x10 bytes, as far as is known
class ObjScarecrowDelegate
{
public:
    ObjScarecrowDelegate() {}
    ObjScarecrowDelegate(ObjScarecrow* owner, bool (ObjScarecrow::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjScarecrow::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683D20 v00

    ObjScarecrow* mOwner; // 4
    s32 mFunction[2]; // 8
};
