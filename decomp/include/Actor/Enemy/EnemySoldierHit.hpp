#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemySubModel;
struct S_001B09B4;

// 0xa38 bytes, as far as is known
struct S_001AFA80
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x100];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x11c];
    s16 unk508; // 508
    u8 unk50A[0x406];
    u8 unk910; // 910
    u8 unk911[0x87];
    EnemySubModel* unk998; // 998
    u8 unk99C[0xc];
    S_001B09B4* unk9A8; // 9A8
    u8 unk9AC[0x14];
    s32 unk9C0; // 9C0
    u8 unk9C4[0x60];
    s32 unkA24; // A24
    s32 unkA28; // A28
    u8 unkA2C[0x5];
    u8 unkA31; // A31
    u8 unkA32; // A32
    u8 unkA33; // A33
    u8 unkA34; // A34
    u8 unkA35[0x3];
};
