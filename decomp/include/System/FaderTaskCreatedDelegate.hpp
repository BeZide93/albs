#pragma once

#include "Types.hpp"

namespace sead { class FaderTaskBase; }
namespace sead { class FaderTaskCreatedDelegate; }
namespace sead { class TaskBase; }

// Tells a fader that the task it leads to is there.
// 0x10 bytes, as far as is known
class sead::FaderTaskCreatedDelegate
{
public:
    virtual void invoke(sead::TaskBase* task); // 0068BC24 v00

    sead::FaderTaskBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
