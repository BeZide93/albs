#pragma once

#include "Types.hpp"

class ContactInfo;
class HammerStop;

// 0x10 bytes, as far as is known
class HammerStopContactDelegate
{
public:
    HammerStopContactDelegate() {}
    HammerStopContactDelegate(HammerStop* owner, bool (HammerStop::*function)(ContactInfo*)) : mOwner(owner) { (bool (HammerStop::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686E5C v00

    HammerStop* mOwner; // 4
    s32 mFunction[2]; // 8
};
