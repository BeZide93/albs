#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;

// Closes the message at its frame of a cutscene.
// 0xc bytes, as far as is known
class DemoMessageCloseCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055EC38 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
};
