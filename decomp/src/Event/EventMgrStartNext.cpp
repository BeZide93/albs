#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

// False if an event is running.
bool EventMgr::startNext()
{
    sead::ListNode* next;
    s32 function;
    Event* current;
    s32 isFree;
    if (mCurrent) {
        isFree = 0;
    } else {
        if (mSuspended.mCount <= 0) {
            if (mWaiting.mCount <= 0) goto L2A;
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
        current = mCurrent;
        if (current) {
            mIsCalculating = true;
            current->calc();
            mIsCalculating = false;
        }
    L2A:;
        isFree = 1;
    }
    return isFree;
}
