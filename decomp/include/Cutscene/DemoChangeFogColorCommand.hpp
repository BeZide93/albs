#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Gfx/Color4u8.hpp"
#include "Types.hpp"

class DemoChangeFogColorCommand;
class DemoMgr;
struct S_0055FB24;

// 0x23c4 bytes, as far as is known
struct S_0055FB24
{
    u8 unk0[0x23b0];
    f32 unk23B0; // 23B0
    s32 unk23B4; // 23B4
    s32 unk23B8; // 23B8
    f32 unk23BC; // 23BC
    u8 unk23C0; // 23C0
    u8 unk23C1[0x3];
};

// Starts to fade the fog to another color at its frame of a cutscene.
// 0x14 bytes, as far as is known
class DemoChangeFogColorCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055FB24 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mFrameNum; // C
    sead::Color4u8 mColor; // 10
};
