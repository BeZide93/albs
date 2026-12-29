#pragma once

#include "Actor/Enemy/SandDiver.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class EnemyBase;
class EnemyGueldMan;
class EnemyGueldManSandDiver;
struct S_C_006E90F4_4;

// 0x8e0 bytes, as far as is known
struct S_C_006E90F4_4
{
    u8 unk0[0x8bc];
    StateMachine<EnemyGueldMan> unk8BC; // 8BC
};

// The owner is an EnemyGueldMan.
// 0x78 bytes, as far as is known
class EnemyGueldManSandDiver : public SandDiver
{
public:
    EnemyGueldManSandDiver(EnemyBase* owner, sead::Vector3f* position, bool a3, f32 depth, f32 radius) : SandDiver(owner, position, a3, depth, radius) {}
    virtual void onSandPillarStart(); // 00675EC8 v00
    virtual void onSandPillarEnd(); // 00675F00 v04
    virtual void onSandPillarHold(); // 00675F28 v08

};
