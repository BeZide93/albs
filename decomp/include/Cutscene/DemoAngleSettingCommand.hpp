#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoAngleSettingCommand;
class DemoMgr;
struct S_0055EBE0;

// 0x1418 bytes, as far as is known
struct S_0055EBE0
{
    u8 unk0[0x1418];
};

// Sets how far an actor is tilted when the camera is steep, at its frame of a cutscene.
// 0x18 bytes, as far as is known
class DemoAngleSettingCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055EBE0 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mActorIndex; // C
    s32 mFrontTilt; // 10
    s32 mBackTilt; // 14
};
