#pragma once

#include "Types.hpp"

class Event;
class FlowPlayer;

// 0x10 bytes, as far as is known
class FlowPlayerCalcDelegate
{
public:
    FlowPlayerCalcDelegate() {}
    FlowPlayerCalcDelegate(FlowPlayer* owner, void (FlowPlayer::*function)(Event*)) : mOwner(owner) { (void (FlowPlayer::*&)(Event*))mFunction = function; }
    virtual void invoke(Event* event); // 0068B664 v00

    FlowPlayer* mOwner; // 4
    s32 mFunction[2]; // 8
};
