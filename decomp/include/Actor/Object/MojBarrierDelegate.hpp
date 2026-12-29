#pragma once

#include "Types.hpp"

class ContactInfo;
class MojBarrier;

// 0x10 bytes, as far as is known
class MojBarrierDelegate
{
public:
    MojBarrierDelegate() {}
    MojBarrierDelegate(MojBarrier* owner, bool (MojBarrier::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojBarrier::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682900 v00

    MojBarrier* mOwner; // 4
    s32 mFunction[2]; // 8
};
