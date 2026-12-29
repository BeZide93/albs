#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjIceBlock;

// 0x10 bytes, as far as is known
class ObjIceBlockDelegate
{
public:
    ObjIceBlockDelegate() {}
    ObjIceBlockDelegate(ObjIceBlock* owner, bool (ObjIceBlock::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjIceBlock::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683144 v00

    ObjIceBlock* mOwner; // 4
    s32 mFunction[2]; // 8
};
