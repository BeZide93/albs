#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Animator;
class PlayerItems;
class PlayerObject;

// 0x60 bytes, as far as is known
class PlayerBottle : public PlayerPart
{
public:
    PlayerBottle(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerBottle, PlayerPart);
    virtual void loadModel(); // 0039F260 v08
    virtual void calc(PlayerObject* player); // 0039F548 v10
    void hideContent(); // 0039F0F0
    void startReleaseBee(); // 0039F100
    void startReleaseFairy(); // 0039F640
    void startEmpty(); // 0039F5B0
    void startDrinkRed(); // 0039F190
    void startDrinkBlue(); // 0039F3B0
    void startDrinkPurple(); // 0039F7A0
    void startDrinkYellow(); // 0039F870
    void startDrinkMilk(); // 0039F480
    void startDrinkHeart(); // 0039F6D0

    Animator* mContentAnimator; // 1C
    u8 unk20[0x40];
};
