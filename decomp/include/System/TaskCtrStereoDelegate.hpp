#pragma once

#include "Types.hpp"

namespace sead { class TaskCtrStereo; }
namespace sead { class TaskCtrStereoDelegate; }

// Calls the draw function for the right eye from its node in the tree of what runs in a frame.
// 0x10 bytes, as far as is known
class sead::TaskCtrStereoDelegate
{
public:
    virtual void invoke(); // 0068B020 v00

    sead::TaskCtrStereo* mOwner; // 4
    s32 mFunction[2]; // 8
};
