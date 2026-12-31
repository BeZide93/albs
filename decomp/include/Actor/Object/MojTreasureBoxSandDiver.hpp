#pragma once

#include "Actor/Enemy/SandDiver.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ActiveActorNode;
class EnemyBase;
class MojTreasureBoxSandDiver;
struct S_00520828;

// 0x4 bytes, as far as is known
struct S_00520828
{
    ActiveActorNode* unk0; // 0
};

// The SandDiver of a treasure box, which a sand pillar can lift out of the sand.
// 0x78 bytes, as far as is known
class MojTreasureBoxSandDiver : public SandDiver
{
public:
    MojTreasureBoxSandDiver(EnemyBase* owner, sead::Vector3f* position, bool a3, f32 depth, f32 radius) : SandDiver(owner, position, a3, depth, radius) {}
    virtual void onSandPillarStart(); // 0067600C v00
    virtual void onSandPillarEnd(); // 00326510 v04
    virtual void onSandPillarHold(); // 00676010 v08

};
