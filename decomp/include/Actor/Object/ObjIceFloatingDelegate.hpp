#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjIceFloating;

// 0x10 bytes, as far as is known
class ObjIceFloatingDelegate
{
public:
    ObjIceFloatingDelegate() {}
    ObjIceFloatingDelegate(ObjIceFloating* owner, bool (ObjIceFloating::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjIceFloating::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684D4C v00

    ObjIceFloating* mOwner; // 4
    s32 mFunction[2]; // 8
};
