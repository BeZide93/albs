#pragma once

#include "Types.hpp"

class ContactInfo;
class PlayerStateSword;

// 0x10 bytes, as far as is known
class PlayerStateSwordDelegate
{
public:
    PlayerStateSwordDelegate() {}
    PlayerStateSwordDelegate(PlayerStateSword* owner, bool (PlayerStateSword::*function)(ContactInfo*)) : mOwner(owner) { (bool (PlayerStateSword::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006857B8 v00

    PlayerStateSword* mOwner; // 4
    s32 mFunction[2]; // 8
};
