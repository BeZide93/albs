#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Cutscene/DemoMessagePosition.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoMgr;

// Shows a message at its frame of a cutscene.
// 0x74 bytes, as far as is known
class DemoMessageCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 00554F34 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    sead::FixedSafeString<32> mFile; // C
    sead::FixedSafeString<32> mLabel; // 38
    DemoMessagePosition mPosition; // 64
    s32 mFrameNum; // 68
    s32 mSpeaker; // 6C
    bool mIsPausing; // 70
    u8 unk71[0x3];
};
