#include "Actor/Item/ItemId.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SelectPowerUp.hpp"
#include "Message/MessageWindow.hpp"
#include "Types.hpp"

bool MenuMgr::isGetItemMessageClosed()
{
    MessageWindow* window = mMessageSlot.mWindow;
    return window && ((u8)window->mState != 0 || (u8)window->mNextState != 0) ? 0 : 1;
}

ItemId MenuMgr::getSelectedPowerUp()
{
    SelectPowerUp* selectPowerUp = mSelectPowerUp;
    return (ItemId)(selectPowerUp ? selectPowerUp->mSelectedItem : 0x2D);
}
