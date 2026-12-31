#pragma once

#include "Minigame/MiniGameEnd.hpp"
#include "Types.hpp"

class MiniGameMgr;

// What the manager of the minigames calls when one ends: a function for each game.
// 0x10 bytes, as far as is known
class MiniGameEndDelegate
{
public:
    MiniGameEndDelegate(MiniGameMgr* owner, void (MiniGameMgr::*function)(MiniGameEnd)) : mOwner(owner) { (void (MiniGameMgr::*&)(MiniGameEnd))mFunction = function; }
    MiniGameEndDelegate() : mOwner(NULL) { (void (MiniGameMgr::*&)(MiniGameEnd))mFunction = NULL; } // 0068B430
    virtual void invoke(MiniGameEnd end); // 0068B3D8 v00

    MiniGameMgr* mOwner; // 4
    s32 mFunction[2]; // 8
};
