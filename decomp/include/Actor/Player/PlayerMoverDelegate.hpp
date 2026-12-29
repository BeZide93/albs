#pragma once

#include "Types.hpp"

class ContactInfo;
class PlayerMover;

// 0x10 bytes, as far as is known
class PlayerMoverDelegate
{
public:
    PlayerMoverDelegate() {}
    PlayerMoverDelegate(PlayerMover* owner, bool (PlayerMover::*function)(ContactInfo*)) : mOwner(owner) { (bool (PlayerMover::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685BAC v00

    PlayerMover* mOwner; // 4
    s32 mFunction[2]; // 8
};
