#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/ItemMenu.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool ItemMenu::isGuideOnButton()
{
    s32 v2;
    if (mGuideY && !mGuideX && !sEventMgr->isFlagOn(0x6D)) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && sPlayerMgr2->getItemLevel(0xC) != 0) {
            v2 = 1;
            return v2;
        }
    }
    v2 = 0;
    return v2;
}
