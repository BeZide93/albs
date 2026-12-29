#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjMediumGanonMagicDark;

// 0x10 bytes, as far as is known
class ObjMediumGanonMagicDarkDelegate
{
public:
    ObjMediumGanonMagicDarkDelegate() {}
    ObjMediumGanonMagicDarkDelegate(ObjMediumGanonMagicDark* owner, bool (ObjMediumGanonMagicDark::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjMediumGanonMagicDark::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006864A8 v00

    ObjMediumGanonMagicDark* mOwner; // 4
    s32 mFunction[2]; // 8
};
