#pragma once

#include "Types.hpp"

enum ShadowLinkItem : u8
{
    cShadowLinkItem_None = 0,
    cShadowLinkItem_Bomb = 1,
    cShadowLinkItem_Boomerang = 2,
    cShadowLinkItem_Bow = 3,
    cShadowLinkItem_Hammer = 4,
    cShadowLinkItem_SandRod = 5,
    cShadowLinkItem_FireRod = 6,
    cShadowLinkItem_IceRod = 7,
    cShadowLinkItem_TornadeRod = 8,
    cShadowLinkItem_HookShot = 9,
    cShadowLinkItem_Kandelaar = 10,
    cShadowLinkItem_InsectNet = 11,
    cShadowLinkItem_HintGlasses = 12,
    cShadowLinkItem_EmptyBottle = 13,
    cShadowLinkItem_PotionRed = 14,
    cShadowLinkItem_PotionBlue = 15,
    cShadowLinkItem_PotionPurple = 16,
    cShadowLinkItem_PotionYellow = 17,
    cShadowLinkItem_Fairy = 18,
    cShadowLinkItem_Bee = 19,
    cShadowLinkItem_GoldenBee = 20,
    cShadowLinkItem_EscapeFruit = 21,
    cShadowLinkItem_StopFruit = 22,
    cShadowLinkItem_Heart = 23,
    cShadowLinkItem_AppleRed = 24,
    cShadowLinkItem_AppleGreen = 25,
    cShadowLinkItem_Message = 26,
    cShadowLinkItem_Milk = 27,
    cShadowLinkItem_MilkMatured = 28,
};


bool isShadowLinkItemConsumable(ShadowLinkItem item); // 004F0460
s32 getShadowLinkItemReward(s32 level, ShadowLinkItem item); // 004F04C4
