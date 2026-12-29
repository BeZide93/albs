#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoForceCullingCommand;
class DemoMgr;
struct S_0055EC28;

// 0x23fc bytes, as far as is known
struct S_0055EC28
{
    u8 unk0[0x23f8];
    s32 unk23F8; // 23F8
};

// 0xc bytes, as far as is known
class DemoForceCullingCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055EC28 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
};
