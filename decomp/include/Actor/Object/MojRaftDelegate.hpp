#pragma once

#include "Types.hpp"

class ContactInfo;
class MojRaft;

// 0x10 bytes, as far as is known
class MojRaftDelegate
{
public:
    MojRaftDelegate() {}
    MojRaftDelegate(MojRaft* owner, bool (MojRaft::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojRaft::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006865BC v00

    MojRaft* mOwner; // 4
    s32 mFunction[2]; // 8
};
