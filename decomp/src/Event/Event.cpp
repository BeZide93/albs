#include "Event/Event.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/EventCallback.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EventMgr::remove(Event* event)
{
    cancel(event);
    Event* current = mCurrent;
    if (current && current == event) {
        current->abort();
        mCurrent = NULL;
    }
}

void Event::end()
{
    EventCallback* endCallback = mEndCallback;
    if (!endCallback) return;
    endCallback->invoke();
}

// An event of a higher priority starts in between.
void Event::suspend()
{

}

void Event::start()
{
    EventCallback* startCallback = mStartCallback;
    if (!startCallback) return;
    startCallback->invoke();
}

// Taken back before it was its turn.
void Event::cancel()
{

}

// Returns true when the event is over.
bool Event::calc()
{
    return false;
}

void Event::resume()
{

}

// The event's object goes away or is dropped while the event runs.
void Event::abort()
{

}

Event::Event(sead::SafeString* name, s8 priority, bool endsOnClear)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mUsesCamera = false;
    mEndsOnClear = endsOnClear;
    mCanInterrupt = false;
    mPriority = priority;
    mStartCallback = NULL;
    mEndCallback = NULL;
    mActorCallback = NULL;
    mWaitingNode.mPrev = NULL;
    mWaitingNode.mNext = NULL;
    mSuspendedNode.mPrev = NULL;
    mSuspendedNode.mNext = NULL;
}

Event::~Event()
{
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2) sEventMgr2->remove(this);
}

// Whether an actor is updated while this event runs.
bool Event::isActorActive(ActorBase* actor)
{
    S_C_006EE328_1C* actorCallback = mActorCallback;
    if (!actorCallback) return (s32)actorCallback;
    return vcall<bool>(actorCallback, 0x0, (s32)actor);
}
