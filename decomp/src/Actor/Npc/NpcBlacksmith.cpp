#include "Actor/Npc/NpcBlacksmith.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Menu/ItemLevel.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Types.hpp"

extern ItemId sNpcBlacksmithOres[4];

bool NpcBlacksmith::updateTalkAction(s32 action)
{
    if (action == 0) {
        mEventPlayer.setVariation(0);
    } else if (action == 1) {
        mEventPlayer.setVariation(1);
    }
    return true;
}

// An ore counts once it is the player's own (level 2 or more).
s32 NpcBlacksmith::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    s32 oreNum = 0;
    s32 i = oreNum;
    do {
        oreNum = oreNum + ((u32)sPlayerMgr->getItemLevel(sNpcBlacksmithOres[i]) >= 2);
        i++;
    } while (i < 4);
    s32 swordLevel = sPlayerMgr->getItemLevel(0);
    if (branch == 0) {
        if ((oreNum != 2 && oreNum != 3) || swordLevel != 3) {
            if (oreNum != 4) return 3;
            if (swordLevel == 4) return 1;
            if (swordLevel == 3) return 2;
            return 3;
        }
    } else if (branch == 1 && oreNum != 0) {
        if (oreNum == 1) return 1;
        if ((oreNum == 2 || oreNum == 3) && swordLevel == 4) return 2;
        return 3;
    }
    return 0;
}

NpcBlacksmith::~NpcBlacksmith()
{

}
