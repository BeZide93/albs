#pragma once

#include "Types.hpp"

class Event;
class GameOverEvent;

// 0x10 bytes, as far as is known
class GameOverEventCalcDelegate
{
public:
    GameOverEventCalcDelegate() {}
    GameOverEventCalcDelegate(GameOverEvent* owner, void (GameOverEvent::*function)(Event*)) : mOwner(owner) { (void (GameOverEvent::*&)(Event*))mFunction = function; }
    virtual void invoke(Event* event); // 0068BA2C v00

    GameOverEvent* mOwner; // 4
    s32 mFunction[2]; // 8
};
