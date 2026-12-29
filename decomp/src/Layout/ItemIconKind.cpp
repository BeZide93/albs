#include "Layout/ItemIconKind.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Layout/ItemIconKind.hpp"

ItemIconKind getUsableItemIconKind(ItemId item)
{
    switch (item) {
    case cItem_Sword:
        return cItemIconKind_Sword;
    case cItem_Shield:
        return cItemIconKind_Shield;
    case cItem_Bomb:
        return cItemIconKind_Bomb;
    case cItem_Boomerang:
        return cItemIconKind_Boomerang;
    case cItem_Bow:
        return cItemIconKind_Bow;
    case cItem_BowLight:
        return cItemIconKind_BowLight;
    case cItem_Hammer:
        return cItemIconKind_Hammer;
    case cItem_SandRod:
        return cItemIconKind_SandRod;
    case cItem_FireRod:
        return cItemIconKind_FireRod;
    case cItem_IceRod:
        return cItemIconKind_IceRod;
    case cItem_TornadeRod:
        return cItemIconKind_TornadoRod;
    case cItem_HookShot:
        return cItemIconKind_HookShot;
    case cItem_Kandelaar:
        return cItemIconKind_Kandelaar;
    case cItem_InsectNet:
        return cItemIconKind_Net;
    case cItem_HintGlasses:
        return cItemIconKind_HintGlasses;
    case cItem_EscapeFruit:
        return cItemIconKind_EscapeFruit;
    case cItem_StopFruit:
        return cItemIconKind_StopFruit;
    case cItem_Bottle0: case cItem_Bottle1: case cItem_Bottle2: case cItem_Bottle3: case cItem_Bottle4:
        switch (sPlayerMgr->getBottleContent(item - 0x12)) {
        case 0:
            return cItemIconKind_Bottle;
        case 1:
            return cItemIconKind_PotionRed;
        case 2:
            return cItemIconKind_PotionBlue;
        case 3:
            return cItemIconKind_PotionPurple;
        case 4:
            return cItemIconKind_PotionYellow;
        case 5:
            return cItemIconKind_Fairy;
        case 6:
            return cItemIconKind_Bee;
        case 7:
            return cItemIconKind_GoldenBee;
        case 8:
            return cItemIconKind_Heart;
        case 9:
            return cItemIconKind_Apple;
        case 10:
            return cItemIconKind_GreenApple;
        case 11:
            return cItemIconKind_Message;
        case 12:
            return cItemIconKind_Milk;
        case 13:
            return cItemIconKind_MatureMilk;
        default:
            break;
        }
        break;
    case cItem_Bell: default:
        break;
    }
    return cItemIconKind_None;
}
