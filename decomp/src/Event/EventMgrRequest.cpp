#include "Actor/ActorCallbacks4.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

// Queues the event, or suspends the current one for it if it may interrupt and has the higher priority.
bool EventMgr::request(Event* event, bool canInterrupt)
{
    bool isCalculating = mIsCalculating;
    if (isCalculating) {
        if (event) {
            Event* current = mCurrent;
            if ((!current || current != event) && !event->mWaitingNode.mNext && !event->mWaitingNode.mPrev && !event->mSuspendedNode.mNext && !event->mSuspendedNode.mPrev) {
                if (event->mCanInterrupt) canInterrupt = true;
                if (!current || !canInterrupt || event->mPriority <= current->mPriority) {
                    s8 priority = event->mPriority;
                    sead::ListNode* next = mWaiting.mStartEnd.mNext;
                    s32 waitingOffset = mWaitingOffset;
                    for (;;) {
                        s32 waiting = (s32)((u8*)next + -waitingOffset);
                        if (waiting == (s32)((u8*)this + -mWaitingOffset + 0x14)) break;
                        if (field<s8>(waiting, 0x13) < priority) {
                            s32 waitingOffset2 = mWaitingOffset;
                            ((sead::ListNode*)(waiting + waitingOffset2))->insertFront((sead::ListNode*)((u8*)event + waitingOffset2));
                            mWaiting.mCount++;
                            return true;
                        }
                        next = (sead::ListNode*)field<s32>(waiting, waitingOffset + 0x4);
                    }
                    mWaiting.mStartEnd.insertFront((sead::ListNode*)((u8*)event + mWaitingOffset));
                    mWaiting.mCount++;
                } else {
                    current->suspend();
                    mSuspended.mStartEnd.insertFront((sead::ListNode*)((u8*)mCurrent + mSuspendedOffset));
                    mSuspended.mCount++;
                    mCurrent = event;
                    event->start();
                }
                return true;
            }
        }
        isCalculating = false;
    }
    return isCalculating;
}

void EventMgr::setFlag(u16 flag, bool isOn)
{
    s32 index = getEventFlagIndex(flag);
    if (index != 0) {
        u32 flags = mFlags[((u32)index >> 5)];
        s32 bit = lsl(1, index & 0x1F);
        mFlags[((u32)index >> 5)] = !isOn ? (s32)(flags & ~bit) : (s32)(bit | flags);
    }
}

bool EventMgr::isAnyFlagOn(u16 first, u16 last)
{
    s32 index = getEventFlagIndex(first);
    s32 lastIndex = getEventFlagIndex(last);
    if ((u32)index > (u32)lastIndex) {
        s32 swapped = lastIndex;
        lastIndex = index;
        index = swapped;
    }
    s32 end = lastIndex + 1;
    if ((u32)index < (u32)end) {
        while ((s32)(mFlags[((u32)index >> 5)] & lsl(1, index & 0x1F)) == 0) {
            index = (u16)(index + 1);
            if ((u32)index >= (u32)end) return false;
        }
        return true;
    }
    return false;
}
