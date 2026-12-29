#pragma once

#include "Types.hpp"

class ContactInfo;
class MojSwitchColor;

// 0x10 bytes, as far as is known
class MojSwitchColorContactDelegate
{
public:
    MojSwitchColorContactDelegate() {}
    MojSwitchColorContactDelegate(MojSwitchColor* owner, bool (MojSwitchColor::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojSwitchColor::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684BDC v00

    MojSwitchColor* mOwner; // 4
    s32 mFunction[2]; // 8
};
