#pragma once

#include "Types.hpp"

class Event;
class TaskFileSelect;

// 0x10 bytes, as far as is known
class TaskFileSelectCalcDelegate
{
public:
    TaskFileSelectCalcDelegate() {}
    TaskFileSelectCalcDelegate(TaskFileSelect* owner, void (TaskFileSelect::*function)(Event*)) : mOwner(owner) { (void (TaskFileSelect::*&)(Event*))mFunction = function; }
    virtual void invoke(Event* event); // 0068B5B4 v00

    TaskFileSelect* mOwner; // 4
    s32 mFunction[2]; // 8
};
