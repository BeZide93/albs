#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Types.hpp"

// Rupees for beating this shadow Link, 50 to 999, from its equipment.
s32 ShadowLinkEntry::getReward()
{
    s32 reward;
    if (mIsPractice) {
        reward = 5;
    } else {
        s32 sum = 0;
        bool hasBoots = mHasBoots;
        if (mHasBadgeBee) sum = 0x32;
        bool hasGanbariPowerUp = mHasGanbariPowerUp;
        if (hasBoots) sum += 0x1E;
        bool hasPowerUpSword = mHasPowerUpSword;
        if (hasGanbariPowerUp) sum += 0x32;
        s8 life = mLife;
        if (hasPowerUpSword) sum += 0x64;
        if (life > 0xC) {
            s32 lifeBonus = (life + (life - 0xC) * 4 - 0xC) * 2;
            sum = sum + ((s32)(lifeBonus + ((u32)(lifeBonus >> 0x1F) >> 0x1E)) >> 2);
        }
        s8 swordLevel = mSwordLevel;
        if (swordLevel != 0) {
            if (swordLevel == 1) {
                sum += 0x64;
            } else if (swordLevel == 2) {
                sum += 0x96;
            } else if (swordLevel == 3) {
                sum += 0xC8;
            }
        }
        s8 shieldLevel = mShieldLevel;
        if (shieldLevel != 0) {
            if (shieldLevel == 1) {
                sum += 0x32;
            } else if (shieldLevel == 2) {
                sum += 0x64;
            }
        }
        s8 clothesLevel = mClothesLevel;
        if (clothesLevel != 0) {
            if (clothesLevel == 1) {
                sum += 0x32;
            } else if (clothesLevel == 2) {
                sum += 0x64;
            }
        }
        s32 sumWithX = sum + getShadowLinkItemReward(mItemLevelX, mItemX);
        reward = getShadowLinkItemReward(mItemLevelY, mItemY) + sumWithX;
        if (reward < 0x32) {
            reward = 0x32;
        } else if (0x3E7 < reward) {
            reward = 0x3E7;
        }
    }
    return reward;
}
