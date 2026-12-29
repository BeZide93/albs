#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0051E5B8;
class WorldRenderer;

// 0x34 bytes, as far as is known
struct S_0051E5B8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
};

bool isSphereInView(WorldRenderer* view, sead::Vector3f* center, f32 radius); // 0051E6D0
