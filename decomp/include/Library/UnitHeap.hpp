#pragma once

#include "Library/OsConfigDsp.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Types.hpp"

namespace nn { namespace fnd { class UnitHeap; } }

// Hands out pieces of one size.
// 0x3c bytes, as far as is known
class nn::fnd::UnitHeap
{
public:
    virtual void vf00(); // 00110470 v00
    void initialize(s32 unitSize, s32 start, s32 size, s32 alignment, s32 options); // 0010FC88
    void* allocate(); // 0010FB48

    nn::fnd::IntrusiveLinkedListNode mNode; // 4
    nn::fnd::UnitHeap* mParent; // C
    nn::fnd::IntrusiveLinkedListNode* mChildren; // 10
    s32 mOptions; // 14
    s32 mUnitSize; // 18
    s32 mStart; // 1C
    s32 mSize; // 20
    s32 mFreeUnits; // 24
    s32 mAlignment; // 28
    s32 mUsedNum; // 2C
    nn::os::CriticalSection mLock; // 30
};
