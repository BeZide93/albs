#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjArrow;

// 0x10 bytes, as far as is known
class ObjArrowDelegate
{
public:
    ObjArrowDelegate() {}
    ObjArrowDelegate(ObjArrow* owner, bool (ObjArrow::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjArrow::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068672C v00

    ObjArrow* mOwner; // 4
    s32 mFunction[2]; // 8
};
