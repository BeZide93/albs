#pragma once

#include "Types.hpp"

class Event;
class StageMgr;

// 0x10 bytes, as far as is known
class StageMgrCalcDelegate
{
public:
    StageMgrCalcDelegate() {}
    StageMgrCalcDelegate(StageMgr* owner, void (StageMgr::*function)(Event*)) : mOwner(owner) { (void (StageMgr::*&)(Event*))mFunction = function; }
    virtual void invoke(Event* event); // 0068B97C v00

    StageMgr* mOwner; // 4
    s32 mFunction[2]; // 8
};
