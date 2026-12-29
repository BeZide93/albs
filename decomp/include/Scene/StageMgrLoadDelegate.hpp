#pragma once

#include "Types.hpp"

class GameLoadArg;
class StageMgr;

// Loads the archive of a stage on the thread for loading.
// 0x10 bytes, as far as is known
class StageMgrLoadDelegate
{
public:
    StageMgrLoadDelegate() {}
    StageMgrLoadDelegate(StageMgr* owner, void (StageMgr::*function)(GameLoadArg*)) : mOwner(owner) { (void (StageMgr::*&)(GameLoadArg*))mFunction = function; }
    virtual void invoke(GameLoadArg* arg); // 0068B9D4 v00

    StageMgr* mOwner; // 4
    s32 mFunction[2]; // 8
};
