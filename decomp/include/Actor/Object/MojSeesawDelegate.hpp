#pragma once

#include "Types.hpp"

class ContactInfo;
class MojSeesaw;

// 0x10 bytes, as far as is known
class MojSeesawDelegate
{
public:
    MojSeesawDelegate() {}
    MojSeesawDelegate(MojSeesaw* owner, bool (MojSeesaw::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojSeesaw::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686B20 v00

    MojSeesaw* mOwner; // 4
    s32 mFunction[2]; // 8
};
