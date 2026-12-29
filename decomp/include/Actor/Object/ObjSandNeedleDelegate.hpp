#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjSandNeedle;

// 0x10 bytes, as far as is known
class ObjSandNeedleDelegate
{
public:
    ObjSandNeedleDelegate() {}
    ObjSandNeedleDelegate(ObjSandNeedle* owner, bool (ObjSandNeedle::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjSandNeedle::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068478C v00

    ObjSandNeedle* mOwner; // 4
    s32 mFunction[2]; // 8
};
