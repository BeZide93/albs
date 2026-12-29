#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerItems;
class PlayerObject;

// 0x60 bytes, as far as is known
class PlayerBell : public PlayerPart
{
public:
    PlayerBell(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerBell, PlayerPart);
    virtual void loadModel(); // 00377364 v08
    virtual void calc(PlayerObject* player); // 003773BC v10

    u8 unk1C[0x44];
};
