#include "Actor/Npc/NpcGameOctorok.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Types.hpp"

void NpcGameOctorok::executeEventEnd()
{
    if (chaseRate(&mAngle, mTargetAngle, 0x2D82D8, 0x7FFFFFFF, 0.1f)) changeState(mFirstState, 0);
}

void NpcGameOctorok::exitHide(s32 next)
{
    mEventPlayer.unk3D = 1;
    show(true);
    mIsUpdateStopped = false;
}

void NpcGameOctorok::enterHide()
{
    mIsUpdateStopped = true;
    hide();
    playAnim(mWaitAnim, -1);
    mEventPlayer.unk3D = 0;
    onEnterWait();
}
