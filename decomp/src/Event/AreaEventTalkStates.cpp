#include "Event/AreaEventTalkStates.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Event/AreaEventTalk.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

// The constructor of the handle of an actor, for arrays.
void constructActorHandle(s32* handle)
{
    *handle = 0;
}

void AreaEventTalk::executeEvent()
{
    Event* current = sEventMgr->mCurrent;
    if ((!current || current != &mAreaTalkEvent) && (u16)mArgs[0] != 0 && !checkHitInRoom(mShape, NULL, 0x100, NULL, NULL)) mStateMachine.change(cState_Wait);
}

void AreaEventTalk::executeStart()
{
    Event* current = sEventMgr->mCurrent;
    if (!current) return;
    if (current != &mAreaTalkEvent) return;
    mStateMachine.change(cState_Event);
}
