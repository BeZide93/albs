#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Types.hpp"

bool NpcBase::hasEmptyBottle()
{
    for (s32 i = 0; i < 5; i++) {
        if (sPlayerMgr->getBottleContent(i) == 0) return true;
    }
    return false;
}
