#pragma once

#include "Types.hpp"

class ContactInfo;
class PlayerStateDash;

// 0x10 bytes, as far as is known
class PlayerStateDashDelegate
{
public:
    PlayerStateDashDelegate() {}
    PlayerStateDashDelegate(PlayerStateDash* owner, bool (PlayerStateDash::*function)(ContactInfo*)) : mOwner(owner) { (bool (PlayerStateDash::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685254 v00

    PlayerStateDash* mOwner; // 4
    s32 mFunction[2]; // 8
};
