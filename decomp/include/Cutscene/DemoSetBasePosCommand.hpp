#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoSetBasePosCommand;
struct S_0055C42C;

// 0x23d4 bytes, as far as is known
struct S_0055C42C
{
    u8 unk0[0x23c8];
    s32 unk23C8; // 23C8
    s32 unk23CC; // 23CC
    s32 unk23D0; // 23D0
};

// Moves the place all positions of a cutscene start from.
// 0x18 bytes, as far as is known
class DemoSetBasePosCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055C42C v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    sead::Vector3f mPosition; // C
};
