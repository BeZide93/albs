#pragma once

#include "Actor/Enemy/SandDiver.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyBase;
class EnemyLeever;
class EnemyLeeverSandDiver;
struct S_C_006E90CC_4;

// 0x8e0 bytes, as far as is known
struct S_C_006E90CC_4
{
    u8 unk0[0x8bc];
    StateMachine<EnemyLeever> unk8BC; // 8BC
};

// The owner is an EnemyLeever.
// 0x78 bytes, as far as is known
class EnemyLeeverSandDiver : public SandDiver
{
public:
    EnemyLeeverSandDiver(EnemyBase* owner, sead::Vector3f* position, bool a3, f32 depth, f32 radius) : SandDiver(owner, position, a3, depth, radius) {}
    virtual void onSandPillarStart(); // 00675DFC v00
    virtual void onSandPillarEnd(); // 00675E00 v04
    virtual void onSandPillarHold(); // 00675E28 v08

};
