#pragma once

#include "Types.hpp"

class ContactInfo;
class MojBoardFall;

// 0x10 bytes, as far as is known
class MojBoardFallDelegate
{
public:
    MojBoardFallDelegate() {}
    MojBoardFallDelegate(MojBoardFall* owner, bool (MojBoardFall::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojBoardFall::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683874 v00

    MojBoardFall* mOwner; // 4
    s32 mFunction[2]; // 8
};
