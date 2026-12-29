#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Cutscene/DemoLightKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class DemoMgr;

// 0x1c bytes, as far as is known
class DemoSetLightPosCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 00582A4C v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    sead::Vector3f mPosition; // C
    DemoLightKind mLights; // 18
};
