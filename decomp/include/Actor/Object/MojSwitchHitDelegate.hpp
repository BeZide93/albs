#pragma once

#include "Types.hpp"

class ContactInfo;
class MojSwitchHit;

// 0x10 bytes, as far as is known
class MojSwitchHitDelegate
{
public:
    MojSwitchHitDelegate() {}
    MojSwitchHitDelegate(MojSwitchHit* owner, bool (MojSwitchHit::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojSwitchHit::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006839E4 v00

    MojSwitchHit* mOwner; // 4
    s32 mFunction[2]; // 8
};
