#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoMgr;

// Loads a file of fog settings, or turns the fog off if there is no name, at its frame of a cutscene.
// 0x48 bytes, as far as is known
class DemoFogSetupCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 00558530 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    sead::FixedSafeString<48> mName; // C
};
