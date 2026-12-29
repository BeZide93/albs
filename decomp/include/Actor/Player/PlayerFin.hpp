#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerFin;
class PlayerItems;
class PlayerObject;
struct S_0053ED14_10;
struct S_0053ED14_10_24;

// 0x28 bytes, as far as is known
struct S_0053ED14_10
{
    u8 unk0[0x24];
    S_0053ED14_10_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_0053ED14_10_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// The flipper on one foot while swimming.
// 0x20 bytes, as far as is known
class PlayerFin : public PlayerPart
{
public:
    PlayerFin(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerFin, PlayerPart);
    virtual void loadModel(); // 003C01BC v08
    virtual void calc(PlayerObject* player); // 003C0228 v10

    bool mIsRight; // 1C
    u8 unk1D[0x3];
};
