#pragma once

#include "Types.hpp"

namespace sead { class Framework; }
namespace sead { class Heap; }
namespace sead { class TaskMgrInitializeArg; }

// 0x18 bytes, as far as is known
class sead::TaskMgrInitializeArg
{
public:
    s32 mMaxCreateNum; // 0
    s32 mStackSize; // 4
    s32 mPriority; // 8
    void* mRootTaskArg; // C
    sead::Heap* mHeap; // 10
    sead::Framework* mFramework; // 14
};
