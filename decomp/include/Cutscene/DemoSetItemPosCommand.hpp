#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class DemoMgr;

// Moves a prop at its frame of a cutscene.
// 0x1c bytes, as far as is known
class DemoSetItemPosCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055C470 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mPropIndex; // C
    sead::Vector3f mPosition; // 10
};
