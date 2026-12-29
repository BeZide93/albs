#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;

// Turns a painting back into its actor at its frame of a cutscene.
// 0x10 bytes, as far as is known
class DemoEndFlatCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 00554F10 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mPaintingIndex; // C
};
