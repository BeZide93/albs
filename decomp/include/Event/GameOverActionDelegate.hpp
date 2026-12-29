#pragma once

#include "Types.hpp"

class GameOverEvent;

// 0x10 bytes, as far as is known
class GameOverActionDelegate
{
public:
    GameOverActionDelegate() {}
    GameOverActionDelegate(GameOverEvent* owner, bool (GameOverEvent::*function)(s32)) : mOwner(owner) { (bool (GameOverEvent::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 action); // 00686A0C v00

    GameOverEvent* mOwner; // 4
    s32 mFunction[2]; // 8
};
