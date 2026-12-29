#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoMgr;
class DemoSkyColorChangeCommand;
struct S_002C44C4_;

// 0x8 bytes, as far as is known
struct S_002C44C4_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// The command SkyColorChange of a cutscene: at its frame, it starts to fade the sky of a MapLoruleCastle.
// 0x3c bytes, as far as is known
class DemoSkyColorChangeCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 0055FBB8 v00

    s32 mFrame; // 4
    s32 mKind; // 8
    sead::FixedSafeString<32> mModelName; // C
    s32 mFrameNum; // 38
};
