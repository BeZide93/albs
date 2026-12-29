#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjTornade;

// 0x10 bytes, as far as is known
class ObjTornadeDelegate
{
public:
    ObjTornadeDelegate() {}
    ObjTornadeDelegate(ObjTornade* owner, bool (ObjTornade::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjTornade::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682C3C v00

    ObjTornade* mOwner; // 4
    s32 mFunction[2]; // 8
};
