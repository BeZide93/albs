#pragma once

#include "Types.hpp"

class DemoMgr;
class Event;

// 0x10 bytes, as far as is known
class DemoMgrCalcDelegate
{
public:
    DemoMgrCalcDelegate(DemoMgr* owner, void (DemoMgr::*function)(Event*)) : mOwner(owner) { (void (DemoMgr::*&)(Event*))mFunction = function; }
    DemoMgrCalcDelegate() {}
    virtual void invoke(Event* event); // 0068B8CC v00

    DemoMgr* mOwner; // 4
    s32 mFunction[2]; // 8
};
