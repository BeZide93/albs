#pragma once

#include "Types.hpp"

class ContactInfo;
class MojJumpStandBase;

// 0x10 bytes, as far as is known
class MojJumpStandDelegate
{
public:
    MojJumpStandDelegate() {}
    MojJumpStandDelegate(MojJumpStandBase* owner, bool (MojJumpStandBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojJumpStandBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685590 v00

    MojJumpStandBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
