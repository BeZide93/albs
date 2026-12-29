#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjMediumGanonTrident;

// 0x10 bytes, as far as is known
class ObjMediumGanonTridentDelegate
{
public:
    ObjMediumGanonTridentDelegate() {}
    ObjMediumGanonTridentDelegate(ObjMediumGanonTrident* owner, bool (ObjMediumGanonTrident::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjMediumGanonTrident::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006863F0 v00

    ObjMediumGanonTrident* mOwner; // 4
    s32 mFunction[2]; // 8
};
