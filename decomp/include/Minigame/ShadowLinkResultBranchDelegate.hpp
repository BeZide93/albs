#pragma once

#include "Types.hpp"

class ShadowLinkResultEvent;

// 0x10 bytes, as far as is known
class ShadowLinkResultBranchDelegate
{
public:
    virtual s32 invoke(s32 branchNum, s32 branch); // 00687364 v00

    ShadowLinkResultEvent* mObject; // 4
    s32 mFunction; // 8
    s32 mAdjust; // C
};
