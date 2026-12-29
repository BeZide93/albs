#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;

// The command BgmFinish of a cutscene.
// 0x10 bytes, as far as is known
class DemoBgmFinishCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055A274 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mFadeOutFrames; // C
};
