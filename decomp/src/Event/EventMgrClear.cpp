#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

// Ends or drops the events that don't survive a change of the scene.
void EventMgr::clear()
{
    sead::ListNode* next;
    s32 function;
    s32 waitingOffset = mWaitingOffset;
    s32 waitingEnd = (s32)((u8*)this + -mWaitingOffset + 0x14);
    s32 waiting = (s32)((u8*)mWaiting.mStartEnd.mNext + -waitingOffset);
    s32 nextWaiting = field<s32>(waiting, waitingOffset + 0x4);
    while (waiting != waitingEnd) {
        if (field<u8>(waiting, 0x11) != 0) {
            ((sead::ListNode*)(waiting + mWaitingOffset))->erase();
            mWaiting.mCount--;
        }
        waiting = nextWaiting - waitingOffset;
        nextWaiting = field<s32>(nextWaiting, 0x4);
    }
    s32 suspendedOffset = mSuspendedOffset;
    s32 suspendedEnd = (s32)((u8*)this + -suspendedOffset + 0x24);
    s32 suspended = (s32)((u8*)mSuspended.mStartEnd.mNext + -suspendedOffset);
    s32 nextSuspended = field<s32>(suspended, suspendedOffset + 0x4);
    while (suspended != suspendedEnd) {
        if (field<u8>(suspended, 0x11) != 0) {
            vcall<void>(suspended, 0x20);
            ((sead::ListNode*)(mSuspendedOffset + suspended))->erase();
            mSuspended.mCount--;
        }
        suspended = nextSuspended - suspendedOffset;
        nextSuspended = field<s32>(nextSuspended, 0x4);
    }
    Event* current = mCurrent;
    if (current) {
        if (!current->mEndsOnClear) return;
        current->end();
        mCurrent = NULL;
    }
    if (mSuspended.mCount <= 0) {
        if (mWaiting.mCount <= 0) return;
        next = mWaiting.popFront();
        if (next) next = (sead::ListNode*)((u8*)next + -mWaitingOffset);
        mCurrent = (Event*)next;
        function = field<s32>(next->mPrev, 0x10);
    } else {
        next = mSuspended.popBack();
        if (next) next = (sead::ListNode*)((u8*)next + -mSuspendedOffset);
        mCurrent = (Event*)next;
        function = field<s32>(next->mPrev, 0x18);
    }
    ((void (*)(s32))function)((s32)next);
    Event* current2 = mCurrent;
    if (current2) {
        mIsCalculating = true;
        current2->calc();
        mIsCalculating = false;
    }
}
