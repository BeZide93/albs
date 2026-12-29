#pragma once

#include "Types.hpp"

class MiniGameMgr;

// A question to the manager of the minigames for each game: whether its time runs, and whether it goes on.
// 0x10 bytes, as far as is known
class MiniGameCheckDelegate
{
public:
    MiniGameCheckDelegate(MiniGameMgr* owner, bool (MiniGameMgr::*function)()) : mOwner(owner) { (bool (MiniGameMgr::*&)())mFunction = function; }
    MiniGameCheckDelegate() : mOwner(NULL) { (bool (MiniGameMgr::*&)())mFunction = NULL; } // 0068C510
    virtual bool invoke(); // 0068C4BC v00

    MiniGameMgr* mOwner; // 4
    s32 mFunction[2]; // 8
};
