#include "Net/ShadowLinkItem.hpp"

#include "Net/ShadowLinkItem.hpp"
#include "Types.hpp"

bool isShadowLinkItemConsumable(ShadowLinkItem item)
{
    s32 isConsumable;
    switch (item - 0xE) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 9: case 10: case 11: case 13: case 14:
        break;
    case 7: case 8: case 12: default:
        if (item != cShadowLinkItem_EscapeFruit && item != cShadowLinkItem_StopFruit) {
            isConsumable = 0;
            return isConsumable;
        }
        break;
    }
    isConsumable = 1;
    return isConsumable;
}

// How many rupees an item of a Shadow Link adds to the reward for it.
s32 getShadowLinkItemReward(s32 level, ShadowLinkItem item)
{
    switch (item) {
    case cShadowLinkItem_Bomb: case cShadowLinkItem_Boomerang: case cShadowLinkItem_Bow: case cShadowLinkItem_Hammer: case cShadowLinkItem_SandRod: case cShadowLinkItem_FireRod: case cShadowLinkItem_IceRod: case cShadowLinkItem_TornadeRod: case cShadowLinkItem_HookShot:
        return level == 2 ? 0x64 : 0x32;
    case cShadowLinkItem_Kandelaar: case cShadowLinkItem_InsectNet:
        if (level != 2) return 0xA;
        break;
    case cShadowLinkItem_HintGlasses: case cShadowLinkItem_EmptyBottle: case cShadowLinkItem_EscapeFruit: case cShadowLinkItem_Message:
        return 1;
    case cShadowLinkItem_PotionRed: case cShadowLinkItem_Fairy: case cShadowLinkItem_Milk: case cShadowLinkItem_MilkMatured:
        return 0x28;
    case cShadowLinkItem_PotionBlue: case cShadowLinkItem_PotionPurple: case cShadowLinkItem_PotionYellow:
        break;
    case cShadowLinkItem_Bee: case cShadowLinkItem_StopFruit:
        return 0x14;
    case cShadowLinkItem_GoldenBee:
        return 0x3C;
    case cShadowLinkItem_Heart: case cShadowLinkItem_AppleRed:
        return 0xA;
    case cShadowLinkItem_AppleGreen:
        return 0x1E;
    case cShadowLinkItem_None: default:
        return 0;
    }
    return 0x50;
}
