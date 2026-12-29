#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjCreepeeBomb;

// 0x10 bytes, as far as is known
class ObjCreepeeBombDelegate
{
public:
    ObjCreepeeBombDelegate() {}
    ObjCreepeeBombDelegate(ObjCreepeeBomb* owner, bool (ObjCreepeeBomb::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjCreepeeBomb::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684CF0 v00

    ObjCreepeeBomb* mOwner; // 4
    s32 mFunction[2]; // 8
};
