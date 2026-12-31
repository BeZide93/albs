#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerItems;
class PlayerObject;

// The paper in Link's hand.
// 0x60 bytes, as far as is known
class PlayerPaper : public PlayerPart
{
public:
    PlayerPaper(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerPaper, PlayerPart);
    virtual void loadModel(); // 0038B204 v08
    virtual void calc(PlayerObject* player); // 0038B25C v10

    u8 unk1C[0x44];
};
