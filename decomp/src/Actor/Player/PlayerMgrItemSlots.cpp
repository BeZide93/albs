#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Menu/ItemMenu.hpp"
#include "Types.hpp"

bool PlayerMgr::clearItemSlots()
{
    mPlayer->mItemSlots[1].setItem((ItemId)-1, false, true);
    mPlayer->mItemSlots[2].setItem((ItemId)-1, false, true);
    return true;
}

void PlayerMgr::setSwordReach(f32 reach)
{
    mPlayer->mSwordReach = reach;
}

bool PlayerMgr::setButtonItem(s32 button, s32 item)
{
    mPlayer->mItemSlots[button].setItem((ItemId)item, false, true);
    return true;
}
