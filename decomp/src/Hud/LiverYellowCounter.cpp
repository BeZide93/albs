#include "Hud/LiverYellowCounter.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 LiverYellowCounter::getNumber()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) return -1;
    return sPlayerMgr2->getLiverYellowNum();
}

sead::SafeString* LiverYellowCounter::getOwnPaneName()
{
    return &sLiverYellowPaneName;
}

sead::SafeString* LiverYellowCounter::getPaneName()
{
    return &sLiverYellowNumberPaneName;
}
