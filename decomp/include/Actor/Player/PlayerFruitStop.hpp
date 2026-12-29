#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerItems;
class PlayerObject;

// 0x20 bytes, as far as is known
class PlayerFruitStop : public PlayerPart
{
public:
    PlayerFruitStop(PlayerItems* items) : PlayerPart(items), mIsUsed(false) {}
    SEAD_RTTI_OVERRIDE(PlayerFruitStop, PlayerPart);
    virtual void loadModel(); // 003C1EEC v08
    virtual void calc(PlayerObject* player); // 003C1F50 v10

    bool mIsUsed; // 1C
    u8 unk1D[0x3];
};
