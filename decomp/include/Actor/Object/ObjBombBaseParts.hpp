#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class Actor;
struct S_001880A4;
struct S_00189580;
struct S_00189580_;
struct S_00542C88;
struct S_00659544;

// 0x18 bytes, as far as is known
struct S_00189580
{
    s32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    s32 unk14; // 14
};

// 0xc bytes, as far as is known
struct S_001880A4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00542C88
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_00659544
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x2d0 bytes, as far as is known
struct S_00189580_
{
    u8 unk0[0x2cc];
    s32 unk2CC; // 2CC
};

void spawnEnemyBomb(sead::Vector3f* position, s32 angle, s32 parentId); // 001880A4
void spawnBomb(sead::Vector3f* position, s32 angle, s16 kind, s32 parentId, f32 throwDistance); // 00188BE4
void spawnGrowingBomb(sead::Vector3f* position, s32 angle, s16 frames, s32 parentId); // 00189494
Actor* setBomb(sead::Vector3f* position, s32 angle, s16 kind, s32* ownerId, s16 level); // 00189580

extern s32 cActorId_ObjBombS;
extern s32 cActorId_ObjBombIce;
extern s32 cActorId_MojLiftIce;
extern s32 cActorId_EnemyDegTail;
extern s32 cActorId_EnemyDegTail2;
