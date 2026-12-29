#pragma once

#include "Types.hpp"

class Event;
class ShadowLinkBattle;

// 0x10 bytes, as far as is known
class ShadowLinkBattleDelegate
{
public:
    virtual void invoke(Event* event); // 0068B60C v00

    ShadowLinkBattle* mObject; // 4
    s32 mFunction; // 8
    s32 mAdjust; // C
};
