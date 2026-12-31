#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;

// 0x18 bytes, as far as is known
class DemoSetLightDirectionCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 00582CB8 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mLight; // C
    f32 mAngleX; // 10
    f32 mAngleY; // 14
};
