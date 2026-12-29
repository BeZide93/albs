#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjEyeBall;

// 0x10 bytes, as far as is known
class ObjEyeBallDelegate
{
public:
    ObjEyeBallDelegate() {}
    ObjEyeBallDelegate(ObjEyeBall* owner, bool (ObjEyeBall::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjEyeBall::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682ACC v00

    ObjEyeBall* mOwner; // 4
    s32 mFunction[2]; // 8
};
