#pragma once

#include "Types.hpp"

class DemoMgr;

// Sets the near plane of the main camera at its frame of a cutscene.
// 0x10 bytes, as far as is known
class DemoCameraNearCommand
{
public:
    virtual void execute(DemoMgr* demoMgr); // 00122C40 v00

    u8 unk4[0x8];
    f32 mNear; // C
};
