#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerItems;
class PlayerObject;

// 0x60 bytes, as far as is known
class PlayerFireRod : public PlayerPart
{
public:
    PlayerFireRod(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerFireRod, PlayerPart);
    virtual void loadModel(); // 003A5990 v08
    virtual void calc(PlayerObject* player); // 003A59E8 v10

    u8 unk1C[0x44];
};
