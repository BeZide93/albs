#pragma once

#include "Types.hpp"

class MiniGameRSMgr;

// 0x10 bytes, as far as is known
class MiniGameRSBranchDelegate
{
public:
    MiniGameRSBranchDelegate() {}
    MiniGameRSBranchDelegate(MiniGameRSMgr* owner, s32 (MiniGameRSMgr::*function)(s32, s32)) : mOwner(owner) { (s32 (MiniGameRSMgr::*&)(s32, s32))mFunction = function; }
    virtual s32 invoke(s32 branchNum, s32 branch); // 006872AC v00

    MiniGameRSMgr* mOwner; // 4
    s32 mFunction[2]; // 8
};
