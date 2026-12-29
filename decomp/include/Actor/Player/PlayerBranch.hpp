#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerItems;
class PlayerObject;

// 0x60 bytes, as far as is known
class PlayerBranch : public PlayerPart
{
public:
    PlayerBranch(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerBranch, PlayerPart);
    virtual void loadModel(); // 0039F940 v08
    virtual void calc(PlayerObject* player); // 0039F998 v10

    u8 unk1C[0x44];
};
