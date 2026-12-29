#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class DemoMgr;

// Moves an actor at its frame of a cutscene.
// 0x1c bytes, as far as is known
class DemoSetPosCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0054F518 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mActorIndex; // C
    sead::Vector3f mPosition; // 10
};
