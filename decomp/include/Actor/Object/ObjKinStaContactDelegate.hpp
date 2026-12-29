#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjKinSta;

// 0x10 bytes, as far as is known
class ObjKinStaContactDelegate
{
public:
    ObjKinStaContactDelegate() {}
    ObjKinStaContactDelegate(ObjKinSta* owner, bool (ObjKinSta::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjKinSta::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686C34 v00

    ObjKinSta* mOwner; // 4
    s32 mFunction[2]; // 8
};
