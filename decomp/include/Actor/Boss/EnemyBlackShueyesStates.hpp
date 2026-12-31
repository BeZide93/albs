#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class HitAttr;
struct S_0032D6FC;
struct S_0032D874_C6C;

// 0x40c bytes, as far as is known
struct S_0032D6FC
{
    u8 unk0[0x3a4];
    HitAttr* unk3A4; // 3A4
    u8 unk3A8[0x34];
    sead::Matrix34f unk3DC; // 3DC
};

// 0x4 bytes, as far as is known
struct S_0032D874_C6C
{
    u8 unk0[0x4];
};

extern s32 sBlackShueyesTurnStep;
