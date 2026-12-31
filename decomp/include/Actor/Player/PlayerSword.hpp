#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorModel;
class PlayerItems;
class PlayerObject;

// The sword in Link's hand: a model for each kind of sword, of which only that of his sword is shown.
// 0x2c bytes, as far as is known
class PlayerSword : public PlayerPart
{
public:
    PlayerSword(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerSword, PlayerPart);
    virtual void loadModel(); // 0038B298 v08
    virtual void calc(PlayerObject* player); // 0038B384 v10

    ActorModel* mModels[4]; // 1C
};
