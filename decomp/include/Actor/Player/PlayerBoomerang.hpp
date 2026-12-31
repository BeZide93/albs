#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Animator;
class PlayerItems;
class PlayerObject;

// 0x20 bytes, as far as is known
class PlayerBoomerang : public PlayerPart
{
public:
    PlayerBoomerang(PlayerItems* items) : PlayerPart(items), mAnimator(NULL) {}
    SEAD_RTTI_OVERRIDE(PlayerBoomerang, PlayerPart);
    virtual void loadModel(); // 003B54E0 v08
    virtual void calc(PlayerObject* player); // 003B5688 v10

    Animator* mAnimator; // 1C
};
