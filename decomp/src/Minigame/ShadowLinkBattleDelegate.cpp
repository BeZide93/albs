#include "Minigame/ShadowLinkBattleDelegate.hpp"

#include "Event/Event.hpp"
#include "Minigame/ShadowLinkBattle.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void ShadowLinkBattleDelegate::invoke(Event* event)
{
    ShadowLinkBattle* object = mObject;
    if (object) {
        if (mFunction == 0) {
            s32 adjust = mAdjust;
            if ((adjust & 1) == 0 || adjust == 0) return;
        }
        pcall<void>(object, &mFunction, (s32)event);
    }
}
