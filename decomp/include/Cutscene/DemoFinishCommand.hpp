#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;

// The last command of a cutscene, which allows the change to the next stage.
// 0xc bytes, as far as is known
class DemoFinishCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0054F504 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
};
