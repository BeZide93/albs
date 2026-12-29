#pragma once

#include "Actor/Enemy/SandDiver.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyBase;
class EnemyDeviland;
class EnemyDevilandSandDiver;
struct S_C_006E90E0_4;
struct S_C_006E90E0_4_98C;
struct S_C_006E90E0_4_98C_20;

// 0x994 bytes, as far as is known
struct S_C_006E90E0_4
{
    u8 unk0[0x8bc];
    StateMachine<EnemyDeviland> unk8BC; // 8BC
    u8 unk8E0[0xac];
    S_C_006E90E0_4_98C* unk98C; // 98C
    s32 unk990; // 990
};

// 0x40 bytes, as far as is known
struct S_C_006E90E0_4_98C
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    S_C_006E90E0_4_98C_20* unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x14];
    s32 unk3C; // 3C
};

// 0x284 bytes, as far as is known
struct S_C_006E90E0_4_98C_20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x270];
    u8 unk280; // 280
    u8 unk281[0x3];
};

// The owner is an EnemyDeviland; its mEffect stops when a sand pillar comes up below it.
// 0x78 bytes, as far as is known
class EnemyDevilandSandDiver : public SandDiver
{
public:
    EnemyDevilandSandDiver(EnemyBase* owner, sead::Vector3f* position, bool a3, f32 depth, f32 radius) : SandDiver(owner, position, a3, depth, radius) {}
    virtual void onSandPillarStart(); // 00675E2C v00
    virtual void onSandPillarEnd(); // 00675EA8 v04
    virtual void onSandPillarHold(); // 00675EC4 v08

};
