#pragma once

#include "Actor/Enemy/SandDiver.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyBase;

// The owner is an EnemyHockBock, which gets its normal body back when a sand pillar comes up below it.
// 0x78 bytes, as far as is known
class EnemyHockBockSandDiver : public SandDiver
{
public:
    EnemyHockBockSandDiver(EnemyBase* owner, sead::Vector3f* position, bool a3, f32 depth, f32 radius) : SandDiver(owner, position, a3, depth, radius) {}
    virtual void onSandPillarStart(); // 00675F2C v00
    virtual void onSandPillarEnd(); // 00675FDC v04
    virtual void onSandPillarHold(); // 00676008 v08

};
