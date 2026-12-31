#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjSalamanderFire;

// 0x10 bytes, as far as is known
class ObjSalamanderFireDelegate
{
public:
    ObjSalamanderFireDelegate() {}
    ObjSalamanderFireDelegate(ObjSalamanderFire* owner, bool (ObjSalamanderFire::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjSalamanderFire::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685AF4 v00

    ObjSalamanderFire* mOwner; // 4
    s32 mFunction[2]; // 8
};
