#pragma once

#include "Types.hpp"

class BgmMgr;

// Calls a function of the music manager.
// 0x10 bytes, as far as is known
class BgmMgrDelegate
{
public:
    BgmMgrDelegate(); // 0010BE44
    virtual void invoke(); // 0068A9E0 v00

    BgmMgr* mObject; // 4
    s32 mFunction; // 8
    s32 mAdjust; // C
};
