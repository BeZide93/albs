#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerItems;
class PlayerObject;

// 0x60 bytes, as far as is known
class PlayerSandRod : public PlayerPart
{
public:
    PlayerSandRod(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerSandRod, PlayerPart);
    virtual void loadModel(); // 003A5AB8 v08
    virtual void calc(PlayerObject* player); // 003A5B10 v10

    u8 unk1C[0x44];
};
