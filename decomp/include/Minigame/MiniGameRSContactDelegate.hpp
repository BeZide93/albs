#pragma once

#include "Types.hpp"

class ContactInfo;
class MiniGameRSMgr;

// 0x10 bytes, as far as is known
class MiniGameRSContactDelegate
{
public:
    MiniGameRSContactDelegate() {}
    MiniGameRSContactDelegate(MiniGameRSMgr* owner, bool (MiniGameRSMgr::*function)(ContactInfo*)) : mOwner(owner) { (bool (MiniGameRSMgr::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006844AC v00

    MiniGameRSMgr* mOwner; // 4
    s32 mFunction[2]; // 8
};
