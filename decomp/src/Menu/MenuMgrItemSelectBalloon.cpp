#include "Math/Vector.hpp"
#include "Menu/ItemSelectBalloon.hpp"
#include "Menu/MenuMgr.hpp"
#include "Types.hpp"

void MenuMgr::showItemSelectBalloon(sead::Vector2f* position, bool isButtonY)
{
    ItemSelectBalloon* itemSelectBalloon = mItemSelectBalloon;
    if (!itemSelectBalloon) return;
    itemSelectBalloon->setPlace(position, (u8)isButtonY);
    mItemSelectBalloon->requestIn();
}
