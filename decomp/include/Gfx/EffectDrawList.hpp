#pragma once

#include "Types.hpp"

class EffectDrawEntry;

// The emitter sets of one layer and the commands that draw them.
// 0x14 bytes, as far as is known
class EffectDrawList
{
public:
    EffectDrawList(); // 002E3DD8

    s32 mNum; // 0
    s32 mMax; // 4
    EffectDrawEntry* mEntries; // 8
    u32* mCommands; // C
    s32 mCommandNum; // 10
};
