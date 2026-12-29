#pragma once

#include "Types.hpp"

class Event;
class TaskStaffroll;

// 0x10 bytes, as far as is known
class TaskStaffrollCalcDelegate
{
public:
    TaskStaffrollCalcDelegate() {}
    TaskStaffrollCalcDelegate(TaskStaffroll* owner, void (TaskStaffroll::*function)(Event*)) : mOwner(owner) { (void (TaskStaffroll::*&)(Event*))mFunction = function; }
    virtual void invoke(Event* event); // 0068B55C v00

    TaskStaffroll* mOwner; // 4
    s32 mFunction[2]; // 8
};
