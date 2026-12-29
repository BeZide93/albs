#pragma once

#include "Types.hpp"

class ContactInfo;
class MassTileIceUnit;

// 0x10 bytes, as far as is known
class MassTileIceContactDelegate
{
public:
    MassTileIceContactDelegate() {}
    MassTileIceContactDelegate(MassTileIceUnit* owner, bool (MassTileIceUnit::*function)(ContactInfo*)) : mOwner(owner) { (bool (MassTileIceUnit::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686D48 v00

    MassTileIceUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
