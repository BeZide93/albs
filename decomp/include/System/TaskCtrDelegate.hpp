#pragma once

#include "Types.hpp"

namespace sead { class TaskCtr; }
namespace sead { class TaskCtrDelegate; }

// Calls the calc and the draw functions for both screens from their nodes in the tree of what runs in a frame.
// 0x10 bytes, as far as is known
class sead::TaskCtrDelegate
{
public:
    virtual void invoke(); // 0068AF30 v00

    sead::TaskCtr* mOwner; // 4
    s32 mFunction[2]; // 8
};
