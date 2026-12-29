#pragma once

#include "Collision/CollisionTriangle.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorProfile;
struct S_0068906C;
struct S_0068906C_;
struct S_0068906C_160;
struct S_0068906C_4;
struct S_0068906C_4_0;
struct S_0068906C_4_8;

// 0x124 bytes, as far as is known
struct S_0068906C
{
    sead::Vector3f unk0; // 0
    u8 unkC[0x4];
    CollisionTriangle unk10; // 10
    CollisionModel unk78; // 78
};

// 0x10 bytes, as far as is known
struct S_0068906C_4
{
    S_0068906C_4_0* unk0; // 0
    s32 unk4; // 4
    S_0068906C_4_8* unk8; // 8
    ActorProfile* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0068906C_4_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0068906C_4_0
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0068906C_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x80 bytes, as far as is known
struct S_0068906C_160
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0xc];
    f32 unk20; // 20
    u8 unk24[0x48];
    u16 unk6C; // 6C
    u8 unk6E[0x2];
    s32 unk70; // 70
    s32 unk74; // 74
    s32 unk78; // 78
    s32 unk7C; // 7C
};

f32 normalizeVector(sead::Vector3f* out, const sead::Vector3f& vector); // 0068906C
