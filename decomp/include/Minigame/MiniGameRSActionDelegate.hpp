#pragma once

#include "Types.hpp"

class MiniGameRSMgr;

// 0x10 bytes, as far as is known
class MiniGameRSActionDelegate
{
public:
    MiniGameRSActionDelegate() {}
    MiniGameRSActionDelegate(MiniGameRSMgr* owner, bool (MiniGameRSMgr::*function)(s32)) : mOwner(owner) { (bool (MiniGameRSMgr::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 action); // 00684508 v00

    MiniGameRSMgr* mOwner; // 4
    s32 mFunction[2]; // 8
};
