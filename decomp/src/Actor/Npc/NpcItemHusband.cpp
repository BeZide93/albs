#include "Actor/Npc/NpcItemHusband.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Menu/ItemLevel.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Types.hpp"

bool NpcItemHusband::updateTalkAction(s32 action)
{
    if (action == 0) sPlayerMgr->setItemLevel(16, 0);
    return true;
}

s32 NpcItemHusband::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    s32 result;
    if (branch == 0 && (u32)sPlayerMgr->getItemLevel(16) >= 2) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

NpcItemHusband::~NpcItemHusband()
{

}
