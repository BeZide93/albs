#pragma once

#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyMoldworm;
class EnemyMoldwormTrailPoint;
struct S_0021A2EC;
struct S_0021A2EC_1360;
struct S_0021A4F0;
struct S_0021A4F0_1360;
namespace xlink { class UserInstanceELink; }

// A place the head has been at; the segments follow along these.
// 0x18 bytes, as far as is known
class EnemyMoldwormTrailPoint
{
public:
    EnemyMoldwormTrailPoint(); // 0021A2DC

    sead::Vector3f mPosition; // 0
    s32 mAngle; // C
    s32 mRoll; // 10
    f32 mAnimFrame; // 14
};

// 0x1378 bytes, as far as is known
struct S_0021A2EC
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x11c];
    s16 unk508; // 508
    u8 unk50A[0x3b2];
    StateMachine<EnemyMoldworm> unk8BC; // 8BC
    u8 unk8E0[0xa30];
    sead::Vector3f unk1310; // 1310
    u8 unk131C[0xc];
    f32 unk1328; // 1328
    f32 unk132C; // 132C
    u8 unk1330[0x8];
    f32 unk1338; // 1338
    u8 unk133C[0x14];
    s32 unk1350; // 1350
    u8 unk1354[0xc];
    S_0021A2EC_1360* unk1360; // 1360
    s32 unk1364; // 1364
    u8 unk1368[0x4];
    s32 unk136C; // 136C
    u8 unk1370[0x5];
    u8 unk1375; // 1375
    u8 unk1376; // 1376
    u8 unk1377[0x1];
};

// 0x1378 bytes, as far as is known
struct S_0021A4F0
{
    u8 unk0[0xc];
    f32 unkC; // C
    u8 unk10[0x334];
    xlink::UserInstanceELink* unk344; // 344
    u8 unk348[0x88];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x4];
    f32 unk3E0; // 3E0
    u8 unk3E4[0x4];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x114];
    s32 unk500; // 500
    u8 unk504[0x3b8];
    StateMachine<EnemyMoldworm> unk8BC; // 8BC
    u8 unk8E0[0xa3c];
    sead::Vector3f unk131C; // 131C
    u8 unk1328[0x4];
    f32 unk132C; // 132C
    u8 unk1330[0xc];
    f32 unk133C; // 133C
    s32 unk1340; // 1340
    u8 unk1344[0xc];
    s32 unk1350; // 1350
    u8 unk1354[0xc];
    S_0021A4F0_1360* unk1360; // 1360
    s32 unk1364; // 1364
    f32 unk1368; // 1368
    s32 unk136C; // 136C
    u8 unk1370; // 1370
    u8 unk1371; // 1371
    u8 unk1372; // 1372
    u8 unk1373; // 1373
    u8 unk1374[0x1];
    u8 unk1375; // 1375
    u8 unk1376[0x2];
};

// 0x4 bytes, as far as is known
struct S_0021A2EC_1360
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0021A4F0_1360
{
    u8 unk0[0x4];
};
