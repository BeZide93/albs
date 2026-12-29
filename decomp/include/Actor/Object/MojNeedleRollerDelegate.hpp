#pragma once

#include "Types.hpp"

class ContactInfo;
class MojNeedleRoller;

// 0x10 bytes, as far as is known
class MojNeedleRollerDelegate
{
public:
    MojNeedleRollerDelegate() {}
    MojNeedleRollerDelegate(MojNeedleRoller* owner, bool (MojNeedleRoller::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojNeedleRoller::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006850E4 v00

    MojNeedleRoller* mOwner; // 4
    s32 mFunction[2]; // 8
};
