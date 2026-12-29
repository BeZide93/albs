#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Menu/ItemLevel.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Types.hpp"

extern ItemId sBottleItems[5];

bool NpcBase::hasBottle()
{
    for (s32 i = 0; i < 5; i++) {
        if ((u32)sPlayerMgr->getItemLevel(sBottleItems[i]) >= 2) return true;
    }
    return false;
}
