#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerItems;
class PlayerObject;

// 0x20 bytes, as far as is known
class PlayerFruitEscape : public PlayerPart
{
public:
    PlayerFruitEscape(PlayerItems* items) : PlayerPart(items), mIsUsed(false) {}
    SEAD_RTTI_OVERRIDE(PlayerFruitEscape, PlayerPart);
    virtual void loadModel(); // 003BB6CC v08
    virtual void calc(PlayerObject* player); // 003BB730 v10

    bool mIsUsed; // 1C
    u8 unk1D[0x3];
};
