#pragma once

#include "Types.hpp"

class AreaEventTalk_;

// 0x10 bytes, as far as is known
class AreaEventTalkBranchDelegate
{
public:
    AreaEventTalkBranchDelegate() {}
    AreaEventTalkBranchDelegate(AreaEventTalk_* owner, s32 (AreaEventTalk_::*function)(s32, s32)) : mOwner(owner) { (s32 (AreaEventTalk_::*&)(s32, s32))mFunction = function; }
    virtual s32 invoke(s32 branchNum, s32 branch); // 006873C0 v00

    AreaEventTalk_* mOwner; // 4
    s32 mFunction[2]; // 8
};
