#pragma once

#include "Types.hpp"

class ContactInfo;
class MojArrowWall;

// 0x10 bytes, as far as is known
class MojArrowWallDelegate
{
public:
    MojArrowWallDelegate() {}
    MojArrowWallDelegate(MojArrowWall* owner, bool (MojArrowWall::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojArrowWall::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683818 v00

    MojArrowWall* mOwner; // 4
    s32 mFunction[2]; // 8
};
