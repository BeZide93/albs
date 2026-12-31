#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Minigame/ShadowLinkBattle.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Types.hpp"

bool ShadowLinkMgr::fillBottle(s32 actorId, ShadowLinkItem item)
{
    ShadowLinkEntry* opponent;
    switch (item - 0x12) {
    case 0: case 1: case 2: case 5: case 6: case 7:
        if (actorId == sPlayerMgr->getPlayerId()) return sPlayerMgr->fillBottle(item);
        opponent = mOpponent;
        if (opponent) {
            s32 isFilled = opponent->fillBottle(item);
            if (isFilled != 0) mBattle->refreshShadowLinkItems();
            return isFilled;
        }
        break;
    case 3: case 4: default:
        opponent = NULL;
        break;
    }
    return (s32)opponent;
}

void ShadowLinkMgr::addPlayerDamage(s32 damage)
{
    ShadowLinkBattle* battle = mBattle;
    if (battle) {
        battle->mPlayerDamage = damage + battle->mPlayerDamage;
        if (damage != 0) battle->setMedalCondition(0x2D);
    }
}
