#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;

// Shows the A button at its frame of a cutscene and waits until it is pressed.
// 0xc bytes, as far as is known
class DemoSetPushACommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 005585C4 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
};
