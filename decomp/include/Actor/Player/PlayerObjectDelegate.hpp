#pragma once

#include "Types.hpp"

class ContactInfo;
class PlayerObject;

// 0x10 bytes, as far as is known
class PlayerObjectDelegate
{
public:
    PlayerObjectDelegate() {}
    PlayerObjectDelegate(PlayerObject* owner, bool (PlayerObject::*function)(ContactInfo*)) : mOwner(owner) { (bool (PlayerObject::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683DD8 v00

    PlayerObject* mOwner; // 4
    s32 mFunction[2]; // 8
};
