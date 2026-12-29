#pragma once

#include "Types.hpp"

class AreaEventTalkEpilogue;

// 0x10 bytes, as far as is known
class AreaEventTalkEpilogueBranchDelegate
{
public:
    AreaEventTalkEpilogueBranchDelegate() {}
    AreaEventTalkEpilogueBranchDelegate(AreaEventTalkEpilogue* owner, s32 (AreaEventTalkEpilogue::*function)(s32, s32)) : mOwner(owner) { (s32 (AreaEventTalkEpilogue::*&)(s32, s32))mFunction = function; }
    virtual s32 invoke(s32 branchNum, s32 branch); // 0068741C v00

    AreaEventTalkEpilogue* mOwner; // 4
    s32 mFunction[2]; // 8
};
