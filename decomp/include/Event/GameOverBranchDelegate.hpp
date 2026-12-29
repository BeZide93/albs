#pragma once

#include "Types.hpp"

class GameOverEvent;

// 0x10 bytes, as far as is known
class GameOverBranchDelegate
{
public:
    GameOverBranchDelegate() {}
    GameOverBranchDelegate(GameOverEvent* owner, s32 (GameOverEvent::*function)(s32, s32)) : mOwner(owner) { (s32 (GameOverEvent::*&)(s32, s32))mFunction = function; }
    virtual s32 invoke(s32 branchNum, s32 branch); // 00687478 v00

    GameOverEvent* mOwner; // 4
    s32 mFunction[2]; // 8
};
