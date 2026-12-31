#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoSetFlatDirCommand;
struct S_0055C448;

// 0x18a4 bytes, as far as is known
struct S_0055C448
{
    u8 unk0[0x18a4];
};

// Mirrors a painting at its frame of a cutscene.
// 0x14 bytes, as far as is known
class DemoSetFlatDirCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055C448 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mPaintingIndex; // C
    bool mIsMirrored; // 10
    u8 unk11[0x3];
};
