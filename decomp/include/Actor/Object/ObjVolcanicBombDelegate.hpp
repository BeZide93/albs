#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjVolcanicBomb;

// 0x10 bytes, as far as is known
class ObjVolcanicBombDelegate
{
public:
    ObjVolcanicBombDelegate() {}
    ObjVolcanicBombDelegate(ObjVolcanicBomb* owner, bool (ObjVolcanicBomb::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjVolcanicBomb::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006851F8 v00

    ObjVolcanicBomb* mOwner; // 4
    s32 mFunction[2]; // 8
};
