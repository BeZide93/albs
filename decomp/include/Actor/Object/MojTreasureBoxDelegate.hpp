#pragma once

#include "Types.hpp"

class ContactInfo;
class MojTreasureBoxBase;

// 0x10 bytes, as far as is known
class MojTreasureBoxDelegate
{
public:
    MojTreasureBoxDelegate() {}
    MojTreasureBoxDelegate(MojTreasureBoxBase* owner, bool (MojTreasureBoxBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojTreasureBoxBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685814 v00

    MojTreasureBoxBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
