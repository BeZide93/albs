#pragma once

#include "Types.hpp"

namespace sead { class Heap; }
namespace sead { class HeapPolicy; }
namespace sead { class SystemInitializeArg; }

// How the task manager makes one of a new task's heaps.
// 0x14 bytes, as far as is known
class sead::HeapPolicy
{
public:
    HeapPolicy(); // 00105C38

    sead::Heap* mParent; // 0
    s32 mSize; // 4
    s32 mFreeSizeLeft; // 8
    s32 mAdjustMargin; // C
    bool mIsAdjusted; // 10
    bool mIsReversed; // 11
    bool mIsOmitted; // 12
    u8 unk13[0x1];
};

namespace sead { void initializeFramework(sead::SystemInitializeArg* arg); } // 00105C5C
namespace sead { void initializeFrameworkCore(sead::SystemInitializeArg* arg); } // 00105C60
