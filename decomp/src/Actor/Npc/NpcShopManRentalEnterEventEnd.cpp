#include "Actor/Npc/NpcShopManRental.hpp"
#include "Types.hpp"

void NpcShopManRental::exitEventEnd(s32 next)
{

}

void NpcShopManRental::enterEventEnd()
{
    mTargetAngle = getHomeAngle();
    if (mTurnsBackAfterTalk) playAnim(mTurnAnim, -1);
    onEnterWait();
}
