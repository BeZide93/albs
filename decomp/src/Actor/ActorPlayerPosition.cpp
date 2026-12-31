#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"

sead::Vector3f* Actor::getPlayerPosition()
{
    return sPlayerMgr->mPlayerPosition;
}

bool Actor::isPlayerScaled()
{
    return sPlayerMgr->isPlayerScaled();
}
