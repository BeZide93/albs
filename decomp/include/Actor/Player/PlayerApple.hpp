#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "Math/Spring.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerItems;
class PlayerObject;

// The apple in Link's hand while he eats it. It shrinks with each bite.
// 0x2c bytes, as far as is known
class PlayerApple : public PlayerPart
{
public:
    PlayerApple(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerApple, PlayerPart);
    virtual void loadModel(); // 0038AF80 v08
    virtual void calc(PlayerObject* player); // 0038AFEC v10
    void startEating(); // 0038AF5C

    bool mIsRed; // 1C
    u8 unk1D[0x3];
    Spring mScale; // 20
    s32 mFrames; // 28
};
