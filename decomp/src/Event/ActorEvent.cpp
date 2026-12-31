#include "Actor/ActorBase.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "Event/ActorEventTypes.hpp"
#include "Event/Event.hpp"
#include "Event/EventCallback.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ActorEvent::end()
{
    sead::ListNode* next2;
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

void ActorEvent::start()
{
    EventCallback* startCallback = mStartCallback;
    if (!startCallback) return;
    startCallback->invoke();
}

void ActorEvent::cancel()
{
    sead::ListNode* next2;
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
}

ActorEvent::ActorEvent(sead::SafeString* name, s32 actorId, s8 priority, bool endsOnClear)
    : Event(name, priority, endsOnClear)
{
    mActorId = actorId;
    mActiveActors.mStartEnd.mNext = &mActiveActors.mStartEnd;
    mActiveActors.mCount = 0;
    mFreeNode = NULL;
    mActiveActors.mStartEnd.mPrev = &mActiveActors.mStartEnd;
    mNodeBuffer = NULL;
    mNodeNumMax = 0;
    if ((s32)((u8*)this + 0x4C) != 0) {
        s32 v = 0;
        s32 i = 7;
        mFreeNode = (ActiveActorNode*)((u8*)this + 0x4C);
        do {
            i--;
            field<s32>(this, v * 4 + 0x4C) = (s32)((u8*)this + v * 4 + 0x58);
            v += 3;
        } while (i != 0);
        field<s32>(this, 0xA0) = 0;
        mNodeBuffer = (ActiveActorNode*)((u8*)this + 0x4C);
        mNodeNumMax = 8;
    }
}

bool ActorEvent::isActorActive(ActorBase* actor)
{
    s32 actorCallback;
    s32 actorId = mActorId;
    s32 id = actor->mId;
    if (actorId == 0 || actorId != id) {
        s32 v = (s32)((u8*)mActiveActors.mStartEnd.mNext + -0x4);
        while ((u32)v != (u32)(s32)&mActorId) {
            s32 v2 = field<s32>(v, 0x0);
            if (v2 != 0 && v2 == id) goto L11;
            v = field<s32>(v, 0x8) - 4;
        }
        actorCallback = (s32)mActorCallback;
        if (actorCallback == 0) return actorCallback;
        return vcall<bool>(actorCallback, 0x0, (s32)actor);
    }
L11:;
    actorCallback = 1;
    return actorCallback;
}
