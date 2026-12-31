#pragma once

#include "Cutscene/DemoCommandKind.hpp"
#include "Cutscene/DemoLinkPart.hpp"
#include "Types.hpp"

class DemoMgr;

// Changes what Link wears at its frame of a cutscene.
// 0x10 bytes, as far as is known
class DemoSetLinkEquipmentCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 004C84F8 v00

    s32 mFrame; // 4
    DemoCommandKind mKind; // 8
    DemoLinkPart mPart; // C
    u8 mLook; // D
    u8 unkE[0x2];
};
