#pragma once

#include "Types.hpp"

// 0x10 bytes, as far as is known
class SoundCommandDelegate
{
public:
    SoundCommandDelegate(); // 0010BE70
    virtual void invoke(s32 param); // 0068B714 v00

    s32 mObject; // 4
    s32 mFunction; // 8
    s32 mAdjust; // C
};
