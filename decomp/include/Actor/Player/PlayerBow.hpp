#pragma once

#include "Actor/Player/PlayerPart.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerBow;
class PlayerItems;
class PlayerModel;
class PlayerObject;
struct S_003639D0;
struct S_003639D0_614;

// 0x618 bytes, as far as is known
struct S_003639D0
{
    u8 unk0[0x3d4];
    f32 unk3D4; // 3D4
    u8 unk3D8[0x4];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    s32 unk3E8; // 3E8
    u8 unk3EC[0x214];
    PlayerModel* unk600; // 600
    u8 unk604[0x10];
    S_003639D0_614* unk614; // 614
};

// 0xa0 bytes, as far as is known
struct S_003639D0_614
{
    u8 unk0[0x9c];
    sead::Vector3f* unk9C; // 9C
};

// 0x60 bytes, as far as is known
class PlayerBow : public PlayerPart
{
public:
    PlayerBow(PlayerItems* items) : PlayerPart(items) {}
    SEAD_RTTI_OVERRIDE(PlayerBow, PlayerPart);
    virtual void loadModel(); // 00363978 v08
    virtual void calc(PlayerObject* player); // 003639D0 v10

    u8 unk1C[0x44];
};
