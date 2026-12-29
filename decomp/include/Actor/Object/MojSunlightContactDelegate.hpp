#pragma once

#include "Types.hpp"

class ContactInfo;
class MojSunlight;

// 0x10 bytes, as far as is known
class MojSunlightContactDelegate
{
public:
    MojSunlightContactDelegate() {}
    MojSunlightContactDelegate(MojSunlight* owner, bool (MojSunlight::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojSunlight::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682E64 v00

    MojSunlight* mOwner; // 4
    s32 mFunction[2]; // 8
};
