#include "Actor/Player/PlayerObject.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/WaitEvent.hpp"
#include "Types.hpp"

bool WaitEvent::requestEnd()
{
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2) {
        Event* current = sEventMgr2->mCurrent;
        if (current && current == this) {
            mIsEndRequested = true;
            return true;
        }
    }
    return false;
}

bool WaitEvent::request(u16 frames)
{
    s32 isRequested;
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2 && sEventMgr2->request(this, false)) {
        isRequested = 1;
        mFrames = frames;
    } else {
        isRequested = 0;
    }
    return isRequested;
}
