#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Menu/ItemMenu.hpp"
#include "Types.hpp"

s32 PlayerMgr::getSwordLevel()
{
    return mPlayer->mItems.getSwordKind();
}

// 0 to 3 for the player's own swords, 4 for any other.
s32 PlayerItems::getSwordKind()
{
    s32 levels = mLevels[0];
    return levels == 2 ? 0 : (levels == 3 ? 1 : (levels == 4 ? 2 : (levels != 5 ? 4 : 3)));
}
