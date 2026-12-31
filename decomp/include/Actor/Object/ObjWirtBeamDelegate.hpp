#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjWirtBeam;

// 0x10 bytes, as far as is known
class ObjWirtBeamDelegate
{
public:
    ObjWirtBeamDelegate() {}
    ObjWirtBeamDelegate(ObjWirtBeam* owner, bool (ObjWirtBeam::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjWirtBeam::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006831FC v00

    ObjWirtBeam* mOwner; // 4
    s32 mFunction[2]; // 8
};
