#include "Hud/MiniGameText.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/ItemSelectBalloon.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SelectPowerUp.hpp"
#include "Types.hpp"

bool MenuMgr::isItemSelectBalloonTouched()
{
    ItemSelectBalloon* itemSelectBalloon = mItemSelectBalloon;
    if (!itemSelectBalloon) return (s32)itemSelectBalloon;
    return itemSelectBalloon->isTouched();
}

bool MenuMgr::isWarpChoicesClosed()
{
    s32 v;
    if ((u16)mBottomSlot.mIndex == 2) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
            v = 0;
            return v;
        }
    }
    v = 1;
    return v;
}

bool MenuMgr::isSelectPowerUpClosed()
{
    SelectPowerUp* selectPowerUp = mSelectPowerUp;
    return selectPowerUp && ((u8)selectPowerUp->mState != 0 || (u8)selectPowerUp->mNextState != 0) ? 0 : 1;
}

bool MenuMgr::isMiniGameTextClosed()
{
    MiniGameText* miniGameText = mMiniGameText;
    return miniGameText && ((u8)miniGameText->mState != 0 || (u8)miniGameText->mNextState != 0) ? 0 : 1;
}
