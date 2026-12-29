#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"

class PlayerItems;
class PlayerObject;

// 0x1c bytes, as far as is known
class PlayerHintGlasses : public PlayerPart
{
public:
    PlayerHintGlasses(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerHintGlasses, PlayerPart);
    virtual void loadModel(); // 003C0128 v08
    virtual void calc(PlayerObject* player); // 003C0180 v10

};
