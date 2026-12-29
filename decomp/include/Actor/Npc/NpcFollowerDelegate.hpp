#pragma once

#include "Types.hpp"

class ContactInfo;
class NpcFollower;

// 0x10 bytes, as far as is known
class NpcFollowerDelegate
{
public:
    NpcFollowerDelegate() {}
    NpcFollowerDelegate(NpcFollower* owner, bool (NpcFollower::*function)(ContactInfo*)) : mOwner(owner) { (bool (NpcFollower::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682FD4 v00

    NpcFollower* mOwner; // 4
    s32 mFunction[2]; // 8
};
