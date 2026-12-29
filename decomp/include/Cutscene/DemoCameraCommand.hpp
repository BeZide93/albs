#pragma once

#include "Types.hpp"

class DemoMgr;

// Starts a camera animation at its frame of a cutscene.
// 0x10 bytes, as far as is known
class DemoCameraCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 001223E4 v00

    s32 mFrame; // 4
    s32 mKind; // 8
    s32 mAnimation; // C
};
