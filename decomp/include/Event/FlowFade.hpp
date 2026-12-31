#pragma once

#include "Scene/ColorFade.hpp"
#include "Types.hpp"

// The fade that a flowchart starts and waits for.
// 0x3c bytes, as far as is known
class FlowFade : public ColorFade
{
public:
    FlowFade();
    ~FlowFade(); // 004D9D5C
    virtual void onEnd(); // 004D9D50 v10

    bool mIsDone; // 38
    u8 unk39[0x3];
};
