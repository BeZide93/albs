#include "Event/WaitEvent.hpp"

#include "Actor/EventPlayerHost.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/ActorEventTypes.hpp"
#include "Event/EventCallback.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void WaitEvent::end()
{
    sead::ListNode* next2;
    mIsEndRequested = false;
    sead::ListNode* next = mActiveActors.mStartEnd.mNext;
    if ((s32)next != (s32)&mActiveActors) {
        do {
            next2 = next->mNext;
            next->erase();
            mActiveActors.mCount--;
            field<s32>(next, -0x4) = (s32)mFreeNode;
            mFreeNode = (ActiveActorNode*)((u8*)next + -0x4);
            next = next2;
        } while ((s32)next2 != (s32)&mActiveActors);
    }
    EventCallback* endCallback = mEndCallback;
    if (!endCallback) return;
    endCallback->invoke();
}

void WaitEvent::start()
{
    EventCallback* startCallback = mStartCallback;
    if (startCallback) startCallback->invoke();
    mIsEndRequested = false;
}

bool WaitEvent::calc()
{
    if (mIsEndRequested) {
        CameraMgr* sCameraMgr2 = sCameraMgr;
        if (!sCameraMgr2 || !sCameraMgr2->mCamera) return true;
    }
    u16 frames = mFrames;
    if (frames != 0) {
        mFrames = frames - 1;
        return false;
    }
    return true;
}

WaitEvent::WaitEvent(s32 actorId, s8 priority)
    : ActorEvent(&sEmptyString, actorId, priority, true)
{
    mFrames = 0;
    mIsEndRequested = false;
}

WaitEvent::~WaitEvent()
{

}
