#pragma once

#include "Types.hpp"

class ContactInfo;
class PlayerColliders;

// 0x10 bytes, as far as is known
class PlayerCollidersDelegate
{
public:
    PlayerCollidersDelegate() {}
    PlayerCollidersDelegate(PlayerColliders* owner, bool (PlayerColliders::*function)(ContactInfo*)) : mOwner(owner) { (bool (PlayerColliders::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685E30 v00

    PlayerColliders* mOwner; // 4
    s32 mFunction[2]; // 8
};
