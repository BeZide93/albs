#pragma once

#include "Types.hpp"

enum ItemIconKind
{
    cItemIconKind_Sword = 0,
    cItemIconKind_Shield = 1,
    cItemIconKind_Clothes = 2,
    cItemIconKind_Bomb = 3,
    cItemIconKind_Boomerang = 4,
    cItemIconKind_Hammer = 5,
    cItemIconKind_HookShot = 6,
    cItemIconKind_Bow = 7,
    cItemIconKind_BowLight = 8,
    cItemIconKind_FireRod = 9,
    cItemIconKind_IceRod = 10,
    cItemIconKind_SandRod = 11,
    cItemIconKind_TornadoRod = 12,
    cItemIconKind_Kandelaar = 13,
    cItemIconKind_Net = 14,
    cItemIconKind_HintGlasses = 15,
    cItemIconKind_EscapeFruit = 16,
    cItemIconKind_StopFruit = 17,
    cItemIconKind_Bottle = 18,
    cItemIconKind_PotionRed = 19,
    cItemIconKind_PotionBlue = 20,
    cItemIconKind_PotionYellow = 21,
    cItemIconKind_PotionPurple = 22,
    cItemIconKind_Fairy = 23,
    cItemIconKind_Bee = 24,
    cItemIconKind_GoldenBee = 25,
    cItemIconKind_Heart = 26,
    cItemIconKind_Apple = 27,
    cItemIconKind_GreenApple = 28,
    cItemIconKind_Milk = 29,
    cItemIconKind_MatureMilk = 30,
    cItemIconKind_Message = 31,
    cItemIconKind_None = 32,
};

#include "Actor/Item/ItemId.hpp"

ItemIconKind getUsableItemIconKind(ItemId item); // 0031BC9C
