#include "Hud/LiverBlueCounter.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Menu/PinParts.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 LiverBlueCounter::getNumber()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) return -1;
    return sPlayerMgr2->getLiverBlueNum();
}

sead::SafeString* LiverBlueCounter::getOwnPaneName()
{
    return &sLiverBluePaneName;
}

sead::SafeString* LiverBlueCounter::getPaneName()
{
    return &sLiverBlueNumberPaneName;
}
