#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjTurtleTurn;

// 0x10 bytes, as far as is known
class ObjTurtleTurnDelegate
{
public:
    ObjTurtleTurnDelegate() {}
    ObjTurtleTurnDelegate(ObjTurtleTurn* owner, bool (ObjTurtleTurn::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjTurtleTurn::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684844 v00

    ObjTurtleTurn* mOwner; // 4
    s32 mFunction[2]; // 8
};
