#include "Actor/Npc/NpcBugBoy.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Types.hpp"

extern s32 sBugBoyBottleContents[2];

void PlayerMgr::emptyBottleWith(BottleContent content)
{
    mPlayer->mItems.emptyBottleWith(content);
}

bool NpcBugBoy::updateTalkAction(s32 action)
{
    if ((u32)action < 2) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) sPlayerMgr2->emptyBottleWith((BottleContent)sBugBoyBottleContents[action]);
    }
    return true;
}

NpcBugBoy::~NpcBugBoy()
{

}
