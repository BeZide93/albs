#pragma once

#include "Types.hpp"

class ContactInfo;
class MojSignboard;

// 0x10 bytes, as far as is known
class MojSignboardDelegate
{
public:
    MojSignboardDelegate() {}
    MojSignboardDelegate(MojSignboard* owner, bool (MojSignboard::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojSignboard::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683988 v00

    MojSignboard* mOwner; // 4
    s32 mFunction[2]; // 8
};
