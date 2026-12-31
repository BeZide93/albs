#pragma once

#include "Scene/SceneAssertDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class AssertEventSlot; }

// One who hears of failed assertions; leaves the list by itself when it is destroyed.
// 0x3c bytes, as far as is known
class sead::AssertEventSlot : public sead::IDisposer
{
public:
    ~AssertEventSlot(); // 00688938

    sead::ListNode mListNode; // 10
    sead::AssertEventSlot* mSelf; // 18
    sead::ListImpl* mList; // 1C
    SceneAssertDelegate* mDelegate; // 20
    SceneAssertDelegate mDefaultDelegate; // 24
    u8 unk34[0x4];
    bool mIsConnected; // 38
    u8 unk39[0x3];
};
