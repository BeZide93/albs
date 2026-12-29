#pragma once

#include "Types.hpp"

class ContactInfo;
class MojPushPull;

// 0x10 bytes, as far as is known
class MojPushPullDelegate
{
public:
    MojPushPullDelegate() {}
    MojPushPullDelegate(MojPushPull* owner, bool (MojPushPull::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojPushPull::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685984 v00

    MojPushPull* mOwner; // 4
    s32 mFunction[2]; // 8
};
