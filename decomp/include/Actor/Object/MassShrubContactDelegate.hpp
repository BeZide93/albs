#pragma once

#include "Types.hpp"

class ContactInfo;
class MassShrubUnit;

// 0x10 bytes, as far as is known
class MassShrubContactDelegate
{
public:
    MassShrubContactDelegate() {}
    MassShrubContactDelegate(MassShrubUnit* owner, bool (MassShrubUnit::*function)(ContactInfo*)) : mOwner(owner) { (bool (MassShrubUnit::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686E00 v00

    MassShrubUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
