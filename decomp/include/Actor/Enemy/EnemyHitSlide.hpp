#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyBase;
class EnemyHitSlide;
struct S_0037BD10_0;
struct S_0037BD10_4;

// Pushes an enemy away from a hit that starts no reaction; its speed changes evenly until the end.
// 0x30 bytes, as far as is known
class EnemyHitSlide
{
public:
    void start(s32 frames, f32 speed, f32 endSpeed); // 0037BD10
    bool update(); // 0037BDC8

    EnemyBase* mEnemy; // 0
    Timer mTimer; // 4
    Timer mTurnTimer; // 10
    s32 mStartAngle; // 1C
    sead::Vector3f mEndVelocity; // 20
    bool mTurnsToPlayer; // 2C
    u8 unk2D[0x3];
};

// 0x3ec bytes, as far as is known
struct S_0037BD10_0
{
    u8 unk0[0x3dc];
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
};

// 0x4 bytes, as far as is known
struct S_0037BD10_4
{
    u8 unk0[0x4];
};
