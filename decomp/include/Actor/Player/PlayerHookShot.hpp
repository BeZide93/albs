#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerItems;
class PlayerObject;

// 0x20 bytes, as far as is known
class PlayerHookShot : public PlayerPart
{
public:
    PlayerHookShot(PlayerItems* items) : PlayerPart(items), mHookMesh(-1) {}
    SEAD_RTTI_OVERRIDE(PlayerHookShot, PlayerPart);
    virtual void loadModel(); // 003AE590 v08
    virtual void calc(PlayerObject* player); // 003AE634 v10
    void showHook(); // 003AE580
    void hideHook(); // 003AE624

    s32 mHookMesh; // 1C
};
