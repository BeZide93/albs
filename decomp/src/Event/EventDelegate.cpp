#include "Actor/ActorBase.hpp"
#include "Event/EventDelegateTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void EventDelegate::vf00(void* arg)
{
    ActorBase* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 adjust = mAdjust;
            if ((adjust & 1) == 0 || adjust == 0) return;
        }
        pcall<void>(object, &mFunction, arg);
    }
}
