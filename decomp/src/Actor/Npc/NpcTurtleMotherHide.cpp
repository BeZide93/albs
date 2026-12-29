#include "Actor/Npc/NpcTurtleMother.hpp"
#include "Types.hpp"

void NpcTurtleMother::exitHide(s32 next)
{
    mEventPlayer.unk3D = 1;
    show(true);
    mIsUpdateStopped = false;
}

void NpcTurtleMother::enterHide()
{
    mIsUpdateStopped = true;
    hide();
    playAnim(mWaitAnim, -1);
    mEventPlayer.unk3D = 0;
    onEnterWait();
}
