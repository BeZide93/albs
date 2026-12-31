#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjFlatLightArrow;

// 0x10 bytes, as far as is known
class ObjFlatLightArrowDelegate
{
public:
    ObjFlatLightArrowDelegate() {}
    ObjFlatLightArrowDelegate(ObjFlatLightArrow* owner, bool (ObjFlatLightArrow::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjFlatLightArrow::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685A98 v00

    ObjFlatLightArrow* mOwner; // 4
    s32 mFunction[2]; // 8
};
