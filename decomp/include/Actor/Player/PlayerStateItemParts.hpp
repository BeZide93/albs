#pragma once

#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/EffectLightStates.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_002902CC_10;
struct S_002902CC_18;
struct S_0033CFB0;
struct S_0033CFB0_;
struct S_0038C0F4_34;
struct S_0038C2E8_30;
struct S_0038C2E8_4C;
struct S_00513D68;
struct S_0055B848;

// 0x624 bytes, as far as is known
struct S_002902CC_10
{
    u8 unk0[0x620];
    s32 unk620; // 620
};

// 0x5c bytes, as far as is known
struct S_002902CC_18
{
    u8 unk0[0x3c];
    PlayerAnim unk3C; // 3C
};

// 0xc bytes, as far as is known
struct S_0033CFB0_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x7c bytes, as far as is known
struct S_0038C2E8_4C
{
    u8 unk0[0x3c];
    PlayerAnim unk3C; // 3C
    PlayerAnim unk5C; // 5C
};

// 0x8 bytes, as far as is known
struct S_0038C2E8_30
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x48 bytes, as far as is known
struct S_0033CFB0
{
    f32 unk0; // 0
    S_0026F748_ unk4; // 4
    f32 unk10; // 10
    s32 unk14; // 14
    sead::Matrix34f unk18; // 18
};

// 0x3ec bytes, as far as is known
struct S_00513D68
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
};

// 0xc bytes, as far as is known
struct S_0055B848
{
    s32 unk0; // 0
    sead::SafeString* unk4; // 4
    s32 unk8; // 8
};

// 0x2c bytes, as far as is known
struct S_0038C0F4_34
{
    u8 unk0[0x2a];
    u16 unk2A; // 2A
};
