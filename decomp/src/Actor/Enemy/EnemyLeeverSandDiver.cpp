#include "Actor/Enemy/EnemyLeeverSandDiver.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyLeever.hpp"
#include "Raw.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void EnemyLeeverSandDiver::onSandPillarStart()
{

}

void EnemyLeeverSandDiver::onSandPillarEnd()
{
    EnemyBase* owner = mOwner;
    if (field<u8>(owner, 0x8C0) == 1) ((StateMachine<EnemyLeever>*)((u8*)owner + 0x8BC))->change(EnemyLeever::cState_Move);
}

void EnemyLeeverSandDiver::onSandPillarHold()
{

}
