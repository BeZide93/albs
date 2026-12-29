#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerItems;
class PlayerObject;

// 0x60 bytes, as far as is known
class PlayerHammer : public PlayerPart
{
public:
    PlayerHammer(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerHammer, PlayerPart);
    virtual void loadModel(); // 0039F9D4 v08
    virtual void calc(PlayerObject* player); // 0039FA3C v10

    u8 unk1C[0x44];
};
