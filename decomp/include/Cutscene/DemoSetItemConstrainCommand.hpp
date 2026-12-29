#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoSetItemConstrainCommand;
struct S_005605F0;

// 0x1458 bytes, as far as is known
struct S_005605F0
{
    u8 unk0[0x1458];
};

// Fixes a prop to the hand of its actor or lets it go at its frame of a cutscene.
// 0x14 bytes, as far as is known
class DemoSetItemConstrainCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 005605F0 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mPropIndex; // C
    bool mIsAttached; // 10
    bool mIsMoved; // 11
    u8 unk12[0x2];
};
