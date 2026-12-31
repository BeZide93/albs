#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

// False if the event was neither waiting nor suspended.
bool EventMgr::cancel(Event* event)
{
    s32 prev;
    if (!event) return false;
    if (!event->mWaitingNode.mNext && !event->mWaitingNode.mPrev && !event->mSuspendedNode.mNext) {
        prev = (s32)event->mSuspendedNode.mPrev;
        if (prev == 0) return prev;
    }
    event->cancel();
    if (mWaiting.indexOf((sead::ListNode*)((u8*)event + mWaitingOffset)) >= 0) {
        ((sead::ListNode*)((u8*)event + mWaitingOffset))->erase();
        mWaiting.mCount--;
    }
    if (mSuspended.indexOf((sead::ListNode*)((u8*)event + mSuspendedOffset)) >= 0) {
        ((sead::ListNode*)((u8*)event + mSuspendedOffset))->erase();
        mSuspended.mCount--;
    }
    prev = 1;
    return prev;
}
