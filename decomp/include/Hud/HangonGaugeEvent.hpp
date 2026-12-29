#pragma once

#include "Event/Event.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Does nothing: keeps the game waiting while the gauge is made longer.
// 0x30 bytes, as far as is known
class HangonGaugeEvent : public Event
{
public:
    HangonGaugeEvent(sead::SafeString* name, s8 priority, bool endsOnClear) : Event(name, priority, endsOnClear) {}
    ~HangonGaugeEvent(); // 0031C460

};
