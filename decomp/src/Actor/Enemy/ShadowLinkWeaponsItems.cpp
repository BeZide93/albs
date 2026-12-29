#include "Actor/Enemy/ShadowLinkWeaponsFar.hpp"
#include "Net/ShadowLinkItem.hpp"

bool ShadowLinkWeapons::isMidItem(ShadowLinkItem item)
{
    return item != cShadowLinkItem_FireRod && item != cShadowLinkItem_IceRod && item != cShadowLinkItem_Bomb && item != cShadowLinkItem_Boomerang && item != cShadowLinkItem_Hammer ? 0 : 1;
}

bool ShadowLinkWeapons::isAreaItem(ShadowLinkItem item)
{
    if (item == cShadowLinkItem_TornadeRod) {
        if ((mItemX == cShadowLinkItem_TornadeRod && mItemLevelX >= 2) || (mItemY == cShadowLinkItem_TornadeRod && mItemLevelY >= 2)) return true;
    } else if (item == cShadowLinkItem_Hammer && ((mItemX == cShadowLinkItem_Hammer && mItemLevelX >= 2) || (mItemY == cShadowLinkItem_Hammer && mItemLevelY >= 2))) {
        return true;
    }
    return false;
}
