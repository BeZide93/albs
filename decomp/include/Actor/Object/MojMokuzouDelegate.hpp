#pragma once

#include "Types.hpp"

class ContactInfo;
class MojMokuzou;

// 0x10 bytes, as far as is known
class MojMokuzouDelegate
{
public:
    MojMokuzouDelegate() {}
    MojMokuzouDelegate(MojMokuzou* owner, bool (MojMokuzou::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojMokuzou::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682A70 v00

    MojMokuzou* mOwner; // 4
    s32 mFunction[2]; // 8
};
