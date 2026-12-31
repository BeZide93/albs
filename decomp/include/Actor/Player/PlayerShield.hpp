#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class PlayerItems;
class PlayerObject;

// 0x60 bytes, as far as is known
class PlayerShield : public PlayerPart
{
public:
    PlayerShield(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerShield, PlayerPart);
    virtual void loadModel(); // 0039FB0C v08
    virtual void calc(PlayerObject* player); // 0039FB94 v10

    ActorModel* mLevelModels[4]; // 1C
    u8 unk2C[0x34];
};
