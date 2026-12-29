#pragma once

#include "Types.hpp"

class ContactInfo;
class MojCurtain;

// 0x10 bytes, as far as is known
class MojCurtainDelegate
{
public:
    MojCurtainDelegate() {}
    MojCurtainDelegate(MojCurtain* owner, bool (MojCurtain::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojCurtain::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068295C v00

    MojCurtain* mOwner; // 4
    s32 mFunction[2]; // 8
};
