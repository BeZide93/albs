#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjHookShot;

// 0x10 bytes, as far as is known
class ObjHookShotDelegate
{
public:
    ObjHookShotDelegate() {}
    ObjHookShotDelegate(ObjHookShot* owner, bool (ObjHookShot::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjHookShot::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006830E8 v00

    ObjHookShot* mOwner; // 4
    s32 mFunction[2]; // 8
};
