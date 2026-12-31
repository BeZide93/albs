#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjSwordBeam;

// 0x10 bytes, as far as is known
class ObjSwordBeamDelegate
{
public:
    ObjSwordBeamDelegate() {}
    ObjSwordBeamDelegate(ObjSwordBeam* owner, bool (ObjSwordBeam::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjSwordBeam::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683D7C v00

    ObjSwordBeam* mOwner; // 4
    s32 mFunction[2]; // 8
};
