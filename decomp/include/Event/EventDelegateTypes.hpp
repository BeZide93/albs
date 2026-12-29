#pragma once

#include "Types.hpp"

class ActorBase;

// 0x10 bytes, as far as is known
class EventDelegate
{
public:
    virtual void vf00(void* arg); // 0068B924 v00

    ActorBase* mObject; // 4
    s32 mFunction; // 8
    s32 mAdjust; // C
};
