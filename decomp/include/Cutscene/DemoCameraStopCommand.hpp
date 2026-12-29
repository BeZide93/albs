#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoCameraStopCommand;
class DemoMgr;
struct S_0055C41C;

// 0x2201 bytes, as far as is known
struct S_0055C41C
{
    u8 unk0[0x2200];
    u8 unk2200; // 2200
};

// Stops the camera animation, or lets it go on, at its frame of a cutscene.
// 0x10 bytes, as far as is known
class DemoCameraStopCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055C41C v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    bool mIsStop; // C
    u8 unkD[0x3];
};
