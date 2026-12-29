#include "Actor/Enemy/ShadowLinkWeaponsFar.hpp"

#include "Net/ShadowLinkItem.hpp"

bool ShadowLinkWeapons::isFarItem(ShadowLinkItem item)
{
    if (item != cShadowLinkItem_Boomerang && item != cShadowLinkItem_Bow && item != cShadowLinkItem_HookShot) {
        if (item == cShadowLinkItem_SandRod) {
            if ((mItemX == cShadowLinkItem_SandRod && mItemLevelX >= 2) || (mItemY == cShadowLinkItem_SandRod && mItemLevelY >= 2)) return true;
        } else if (item == cShadowLinkItem_FireRod && ((mItemX == cShadowLinkItem_FireRod && mItemLevelX >= 2) || (mItemY == cShadowLinkItem_FireRod && mItemLevelY >= 2))) {
            return true;
        }
        return false;
    }
    return true;
}
