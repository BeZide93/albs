#pragma once

#include "Types.hpp"

class ContactInfo;
class MojSwitchSunlight;

// 0x10 bytes, as far as is known
class MojSwitchSunlightDelegate
{
public:
    MojSwitchSunlightDelegate() {}
    MojSwitchSunlightDelegate(MojSwitchSunlight* owner, bool (MojSwitchSunlight::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojSwitchSunlight::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006859E0 v00

    MojSwitchSunlight* mOwner; // 4
    s32 mFunction[2]; // 8
};
