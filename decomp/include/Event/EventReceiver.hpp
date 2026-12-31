#pragma once

#include "Event/EventDelegateTypes.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// Whoever wants to be called in every frame with the event that is running.
// 0x3c bytes, as far as is known
class EventReceiver : public sead::IDisposer
{
public:
    EventReceiver() {}
    template <class Delegate> explicit EventReceiver(const Delegate& delegate) : mSelf(this), mList(NULL), mDelegate(&mDefaultDelegate), mIsRegistered(false) { new (&mDefaultDelegate) Delegate(delegate); }
    ~EventReceiver(); // 006888E0

    sead::ListNode mListNode; // 10
    EventReceiver* mSelf; // 18
    sead::ListImpl* mList; // 1C
    EventDelegate* mDelegate; // 20
    EventDelegate mDefaultDelegate; // 24
    u8 unk34[0x4];
    bool mIsRegistered; // 38
    u8 unk39[0x3];
};
