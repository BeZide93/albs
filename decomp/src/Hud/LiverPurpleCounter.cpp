#include "Hud/LiverPurpleCounter.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 LiverPurpleCounter::getNumber()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) return -1;
    return sPlayerMgr2->getLiverPurpleNum();
}

sead::SafeString* LiverPurpleCounter::getOwnPaneName()
{
    return &sLiverPurplePaneName;
}

sead::SafeString* LiverPurpleCounter::getPaneName()
{
    return &sLiverPurpleNumberPaneName;
}
