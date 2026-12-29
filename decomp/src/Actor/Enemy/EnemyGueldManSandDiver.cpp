#include "Actor/Enemy/EnemyGueldManSandDiver.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyGueldMan.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Raw.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void EnemyGueldManSandDiver::onSandPillarStart()
{
    EnemyBase* owner = mOwner;
    if ((u8)owner->mReaction->mStateMachine.mState != 0) owner->startReaction(cRT_None);
    ((StateMachine<EnemyGueldMan>*)((u8*)owner + 0x8BC))->change(EnemyGueldMan::cState_SandUpStop);
}

void EnemyGueldManSandDiver::onSandPillarEnd()
{
    EnemyBase* owner = mOwner;
    if (field<u8>(owner, 0x8C0) == 5) ((StateMachine<EnemyGueldMan>*)((u8*)owner + 0x8BC))->change(EnemyGueldMan::cState_Fall);
}

void EnemyGueldManSandDiver::onSandPillarHold()
{

}
