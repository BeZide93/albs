#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoSetFlatParamCommand;
struct S_0055EC74;

// 0x18a4 bytes, as far as is known
struct S_0055EC74
{
    u8 unk0[0x18a4];
};

// Sets the part of the texture that a painting shows, and how big it is, at its frame of a cutscene.
// 0x28 bytes, as far as is known
class DemoSetFlatParamCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055EC74 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    s32 mPaintingIndex; // C
    sead::Vector3f mTextureCenter; // 10
    f32 mTextureScale; // 1C
    f32 mWidth; // 20
    f32 mHeight; // 24
};
