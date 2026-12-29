#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"

// Whether the event is neither running, waiting nor suspended.
bool EventMgr::isUnused(Event* event)
{
    Event* current = mCurrent;
    return (!current || current != event) && !event->mWaitingNode.mNext && !event->mWaitingNode.mPrev && !event->mSuspendedNode.mNext && !event->mSuspendedNode.mPrev ? 1 : 0;
}
