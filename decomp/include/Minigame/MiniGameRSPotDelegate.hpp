#pragma once

#include "Types.hpp"

class ContactInfo;
class MiniGameRSPot;

// 0x10 bytes, as far as is known
class MiniGameRSPotDelegate
{
public:
    MiniGameRSPotDelegate() {}
    MiniGameRSPotDelegate(MiniGameRSPot* owner, bool (MiniGameRSPot::*function)(ContactInfo*)) : mOwner(owner) { (bool (MiniGameRSPot::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006845C0 v00

    MiniGameRSPot* mOwner; // 4
    s32 mFunction[2]; // 8
};
