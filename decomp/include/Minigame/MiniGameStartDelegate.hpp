#pragma once

#include "Types.hpp"

class MiniGameMgr;

// What the manager of the minigames calls when one starts: a function for each game.
// 0x10 bytes, as far as is known
class MiniGameStartDelegate
{
public:
    MiniGameStartDelegate(MiniGameMgr* owner, void (MiniGameMgr::*function)()) : mOwner(owner) { (void (MiniGameMgr::*&)())mFunction = function; }
    MiniGameStartDelegate() : mOwner(NULL) { (void (MiniGameMgr::*&)())mFunction = NULL; } // 0068A694
    virtual void invoke(); // 0068A644 v00

    MiniGameMgr* mOwner; // 4
    s32 mFunction[2]; // 8
};
