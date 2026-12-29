#pragma once

#include "Types.hpp"

class ContactInfo;
class MiniGameRSObj;

// 0x10 bytes, as far as is known
class MiniGameRSObjDelegate
{
public:
    MiniGameRSObjDelegate() {}
    MiniGameRSObjDelegate(MiniGameRSObj* owner, bool (MiniGameRSObj::*function)(ContactInfo*)) : mOwner(owner) { (bool (MiniGameRSObj::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684564 v00

    MiniGameRSObj* mOwner; // 4
    s32 mFunction[2]; // 8
};
