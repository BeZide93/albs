#pragma once

#include "Types.hpp"

class ContactInfo;
class MojWindowSunlight;

// 0x10 bytes, as far as is known
class MojWindowSunlightDelegate
{
public:
    MojWindowSunlightDelegate() {}
    MojWindowSunlightDelegate(MojWindowSunlight* owner, bool (MojWindowSunlight::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojWindowSunlight::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685A3C v00

    MojWindowSunlight* mOwner; // 4
    s32 mFunction[2]; // 8
};
