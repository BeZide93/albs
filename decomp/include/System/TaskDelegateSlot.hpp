#pragma once

#include "Scene/SceneCreatedDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class TaskDelegateSlot; }

// Whoever wants to be told when the task that was asked for is there.
// 0x3c bytes, as far as is known
class sead::TaskDelegateSlot : public sead::IDisposer
{
public:
    ~TaskDelegateSlot(); // 00688A00

    sead::ListNode mListNode; // 10
    sead::TaskDelegateSlot* mSelf; // 18
    sead::ListImpl* mList; // 1C
    SceneCreatedDelegate* mDelegate; // 20
    SceneCreatedDelegate mDefaultDelegate; // 24
    u8 unk34[0x4];
    bool mIsConnected; // 38
    u8 unk39[0x3];
};
