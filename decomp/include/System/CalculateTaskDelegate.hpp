#pragma once

#include "Types.hpp"

namespace sead { class CalculateTask; }
namespace sead { class CalculateTaskDelegate; }

// Calls the calc of a task from its node in the tree of what runs in a frame.
// 0x10 bytes, as far as is known
class sead::CalculateTaskDelegate
{
public:
    virtual void invoke(); // 0068AE90 v00

    sead::CalculateTask* mOwner; // 4
    s32 mFunction[2]; // 8
};
