#include "Actor/Npc/NpcBlacksmithUra.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Menu/ItemLevel.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Types.hpp"

extern s32 sNpcBlacksmithUraOres[4];

// The answer to the first branch of his flow, for a player whose sword has level 4: 0, 1 or 2 when two, three or all four kinds of ore have level 2. Else 3.
s32 NpcBlacksmithUra::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    s32 answer;
    s32 upgradedNum = 0;
    s32 i = upgradedNum;
    do {
        upgradedNum = upgradedNum + ((u32)sPlayerMgr->getItemLevel(sNpcBlacksmithUraOres[i]) >= 2);
        i++;
    } while (i < 4);
    s32 itemLevel = sPlayerMgr->getItemLevel(0);
    if (branch == 0) {
        if (upgradedNum == 2) {
            if (itemLevel == 4) return 0;
        } else if (upgradedNum == 3) {
            if (itemLevel == 4) {
                answer = 1;
                return answer;
            }
        } else if (upgradedNum == 4 && itemLevel == 4) {
            answer = 2;
            return answer;
        }
        answer = 3;
        return answer;
    }
    return 0;
}

NpcBlacksmithUra::~NpcBlacksmithUra()
{

}
