#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerItems;
class PlayerObject;

// 0x60 bytes, as far as is known
class PlayerPackage : public PlayerPart
{
public:
    PlayerPackage(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerPackage, PlayerPart);
    virtual void loadModel(); // 003A5A24 v08
    virtual void calc(PlayerObject* player); // 003A5A7C v10

    u8 unk1C[0x44];
};
