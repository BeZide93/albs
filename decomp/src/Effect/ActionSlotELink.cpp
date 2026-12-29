#include "Effect/ActionSlotELink.hpp"

#include "Actor/Npc/NpcHinox.hpp"
#include "Effect/UserInstanceELink.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

// Kills the effects that the slot's action has made and forgets the action.
void xlink::ActionSlotELink::reset(xlink::UserInstanceELink* user)
{
    s32 offset = user->mEvents.mOffset;
    xlink::EventELink* event = (xlink::EventELink*)((u8*)user->mEvents.mStartEnd.mNext + -offset);
    while ((u32)(s32)event != (u32)(s32)((u8*)user + -user->mEvents.mOffset + 0x44)) {
        s32 nextEvent = field<s32>(event, offset + 0x4) - offset;
        if (event->mActionSlot == this) {
            event->mFlags = event->mFlags & ~0x44 | 8;
            event->killEmitterSet();
            event->mUser = NULL;
            ((sead::ListNode*)((u8*)event + user->mEvents.mOffset))->erase();
            user->mEvents.mCount--;
        }
        event = (xlink::EventELink*)nextEvent;
    }
    xlink::ResActionELink* action = mAction;
    if (action) {
        xlink::TriggerStateELink* triggerStates = user->mTriggerStates;
        if (triggerStates) {
            s32 triggerIndex = action->mFirstTrigger;
            if (action->mLastTrigger + 1 > triggerIndex) {
                do {
                    xlink::TriggerStateELink* triggerState = &triggerStates[triggerIndex];
                    triggerIndex++;
                    triggerState->mHandle.mEvent = NULL;
                    triggerState->mHandle.mId = 0;
                } while (mAction->mLastTrigger + 1 > triggerIndex);
            }
        }
        mAction = NULL;
    }
}
