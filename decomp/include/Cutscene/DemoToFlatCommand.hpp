#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class DemoMgr;

// Turns an actor into a painting at its frame of a cutscene.
// 0x20 bytes, as far as is known
class DemoToFlatCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0054F5E8 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    sead::Vector3f mPosition; // C
    s32 mPaintingIndex; // 18
    bool mHasPosition; // 1C
    u8 unk1D[0x3];
};
