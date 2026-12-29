#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjStopGoroNeedle;

// 0x10 bytes, as far as is known
class ObjStopGoroNeedleDelegate
{
public:
    ObjStopGoroNeedleDelegate() {}
    ObjStopGoroNeedleDelegate(ObjStopGoroNeedle* owner, bool (ObjStopGoroNeedle::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjStopGoroNeedle::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685B50 v00

    ObjStopGoroNeedle* mOwner; // 4
    s32 mFunction[2]; // 8
};
