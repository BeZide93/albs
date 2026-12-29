#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjOctorokRock;

// 0x10 bytes, as far as is known
class ObjOctorokRockDelegate
{
public:
    ObjOctorokRockDelegate() {}
    ObjOctorokRockDelegate(ObjOctorokRock* owner, bool (ObjOctorokRock::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjOctorokRock::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684DA8 v00

    ObjOctorokRock* mOwner; // 4
    s32 mFunction[2]; // 8
};
