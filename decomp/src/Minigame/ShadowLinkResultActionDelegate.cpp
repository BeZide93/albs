#include "Minigame/ShadowLinkResultActionDelegate.hpp"

#include "Minigame/ShadowLinkResultEvent.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool ShadowLinkResultActionDelegate::invoke(s32 action)
{
    ShadowLinkResultEvent* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 adjust = mAdjust;
            if ((adjust & 1) == 0 || adjust == 0) return false;
        }
        return pcall<bool>(object, &mFunction, action);
    }
    return false;
}
