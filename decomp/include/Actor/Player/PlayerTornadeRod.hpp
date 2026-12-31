#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Animator;
class PlayerItems;
class PlayerObject;

// 0x60 bytes, as far as is known
class PlayerTornadeRod : public PlayerPart
{
public:
    PlayerTornadeRod(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerTornadeRod, PlayerPart);
    virtual void loadModel(); // 003A5B4C v08
    virtual void calc(PlayerObject* player); // 003A5C50 v10
    void playAttack(); // 003A5CC4

    Animator* mAnimator; // 1C
    u8 unk20[0x40];
};
