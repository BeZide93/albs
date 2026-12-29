#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"

class PlayerItems;
class PlayerObject;

// 0x1c bytes, as far as is known
class PlayerNet : public PlayerPart
{
public:
    PlayerNet(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerNet, PlayerPart);
    virtual void loadModel(); // 003B56FC v08
    virtual void calc(PlayerObject* player); // 003B5754 v10

};
