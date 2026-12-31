#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00399B7C_4;
struct S_00399FD8_4;
namespace xlink { class UserInstanceELink; }

// 0x348 bytes, as far as is known
struct S_00399B7C_4
{
    u8 unk0[0x344];
    xlink::UserInstanceELink* unk344; // 344
};

// 0x3ec bytes, as far as is known
struct S_00399FD8_4
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
};
