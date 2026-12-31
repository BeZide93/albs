#pragma once

#include "Types.hpp"

class ShadowLinkResultEvent;

// 0x10 bytes, as far as is known
class ShadowLinkResultActionDelegate
{
public:
    virtual bool invoke(s32 action); // 006858CC v00

    ShadowLinkResultEvent* mObject; // 4
    s32 mFunction; // 8
    s32 mAdjust; // C
};
