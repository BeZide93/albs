#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;

// Holds the cutscene until the message that is shown has been read.
// 0xc bytes, as far as is known
class DemoWaitCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055A2F8 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
};
