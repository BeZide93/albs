#pragma once

#include "Types.hpp"

class Event;
class HangonGauge;

// 0x10 bytes, as far as is known
class HangonGaugeCalcDelegate
{
public:
    HangonGaugeCalcDelegate() {}
    HangonGaugeCalcDelegate(HangonGauge* owner, void (HangonGauge::*function)(Event*)) : mOwner(owner) { (void (HangonGauge::*&)(Event*))mFunction = function; }
    virtual void invoke(Event* event); // 0068B6BC v00

    HangonGauge* mOwner; // 4
    s32 mFunction[2]; // 8
};
