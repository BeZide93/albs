#pragma once

#include "Library/FaderTaskBase.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

namespace sead { class TaskBase; }
namespace sead { class TaskCreateContext; }

// A task that was asked for and is not running yet.
// 0x9c bytes, as far as is known
class sead::TaskCreateContext
{
public:
    sead::TaskBase* mTask; // 0
    sead::TaskCreateArg mArg; // 4
    s32 mCreateEvent; // 84
    sead::ListImpl mSlots; // 88
    sead::ListNode mListNode; // 94
};
