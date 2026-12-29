#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjMediumGanonFireObj;

// 0x10 bytes, as far as is known
class ObjMediumGanonFireObjDelegate
{
public:
    ObjMediumGanonFireObjDelegate() {}
    ObjMediumGanonFireObjDelegate(ObjMediumGanonFireObj* owner, bool (ObjMediumGanonFireObj::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjMediumGanonFireObj::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686394 v00

    ObjMediumGanonFireObj* mOwner; // 4
    s32 mFunction[2]; // 8
};
