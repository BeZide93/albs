#pragma once

#include "Types.hpp"

class ContactInfo;
class MojWaterMoveStatue;

// 0x10 bytes, as far as is known
class MojWaterMoveStatueDelegate
{
public:
    MojWaterMoveStatueDelegate() {}
    MojWaterMoveStatueDelegate(MojWaterMoveStatue* owner, bool (MojWaterMoveStatue::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojWaterMoveStatue::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685D1C v00

    MojWaterMoveStatue* mOwner; // 4
    s32 mFunction[2]; // 8
};
