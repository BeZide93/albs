#include "Minigame/ShadowLinkBattle.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Types.hpp"

void ShadowLinkMgr::setMedalCondition(s32 medal)
{
    ShadowLinkBattle* battle = mBattle;
    if (!battle) return;
    battle->setMedalCondition(medal);
}
