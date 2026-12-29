#pragma once

#include "Types.hpp"

namespace nn { namespace os { class EventSignaler; } }
namespace nn { namespace os { class LightEvent; } }

// Wakes who waits for an event when it is called. Six are made at the start; no use of them was found.
// 0x14 bytes, as far as is known
class nn::os::EventSignaler
{
public:
    virtual void signal(); // 00676AE8 v00

    u8 unk4[0xc];
    nn::os::LightEvent* mEvent; // 10
};
