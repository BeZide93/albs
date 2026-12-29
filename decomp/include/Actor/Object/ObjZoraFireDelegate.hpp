#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjZoraFire;

// 0x10 bytes, as far as is known
class ObjZoraFireDelegate
{
public:
    ObjZoraFireDelegate() {}
    ObjZoraFireDelegate(ObjZoraFire* owner, bool (ObjZoraFire::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjZoraFire::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683258 v00

    ObjZoraFire* mOwner; // 4
    s32 mFunction[2]; // 8
};
