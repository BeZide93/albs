#include "Actor/Enemy/EnemyHockBockSandDiver.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyHockBock.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/SandDiver.hpp"
#include "Raw.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void EnemyHockBockSandDiver::onSandPillarStart()
{
    f32 x;
    EnemyBase* owner = mOwner;
    setShapeAttribute(owner->mBodyShape, 0, 0, 1);
    setShapeAttribute(owner->mBody2Shape, 0, 0, 1);
    owner->mBodyOffset.x = field<f32>(owner, 0xA74);
    owner->mBodyOffset.y = field<f32>(owner, 0xA78);
    owner->mBodyOffset.z = field<f32>(owner, 0xA7C);
    owner->mAttackOffset.x = field<f32>(owner, 0xA74);
    owner->mAttackOffset.y = field<f32>(owner, 0xA78);
    owner->mAttackOffset.z = field<f32>(owner, 0xA7C);
    owner->mBodySize.x = field<f32>(owner, 0xA80);
    owner->mBodySize.y = field<f32>(owner, 0xA84);
    owner->mBodySize.z = field<f32>(owner, 0xA88);
    owner->enablePush();
    owner->mVelocity.x = 0.0f;
    owner->mVelocity.y = 0.0f;
    owner->mVelocity.z = 0.0f;
    ((StateMachine<EnemyHockBock>*)((u8*)owner + 0x8BC))->change(EnemyHockBock::cState_InSandPillar);
    field<u8>(owner, 0xB3D) = 0;
}

void EnemyHockBockSandDiver::onSandPillarEnd()
{
    EnemyBase* owner = mOwner;
    ((SandDiver*)((u8*)owner + 0x8E0))->dive(toInt(owner->getAnimFrameMax()), 0.0f);
}

void EnemyHockBockSandDiver::onSandPillarHold()
{

}
