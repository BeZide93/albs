#pragma once

#include "Types.hpp"

class Plane;
class Ray;
struct S_002569FC_10;
struct S_002569FC__;
struct S_00409610;

// 0x28 bytes, as far as is known
struct S_002569FC__
{
    f32 unk0; // 0
    S_00409610* unk4; // 4
    S_00409610* unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    u8 unk14[0x4];
    f32 unk18; // 18
    s32 unk1C; // 1C
    S_00409610* unk20; // 20
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_002569FC_10
{
    S_002569FC_10* unk0; // 0
};

s32 intersectRayPlane(Ray* ray, Plane* plane, f32* t); // 0068B070
