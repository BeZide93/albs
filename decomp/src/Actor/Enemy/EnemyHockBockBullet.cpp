#include "Actor/Enemy/EnemyHockBockBullet.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyHockBock.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_00696F18[];
extern s32 data_00696F20;
extern s32 data_00696F24;

EnemyReactionKind EnemyHockBockBullet::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind v = reaction;
    if (reaction == cRT_AttackBack) {
        mStateMachine.change(cState_Die);
        return cRT_None;
    }
    if (v == cRT_SandPillarLiftUp) v = cRT_None;
    return v;
}

void EnemyHockBockBullet::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 1 && state != 2 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    mVelocity.y = -getMaxFallSpeed();
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

EnemyHockBockBullet::EnemyHockBockBullet(ActorParam* param)
    : EnemyBase(param, &sEnemyHockBockBulletParam)
{
    sead::Vector3f velocity;
    sead::Vector3f scale;
    f32 x;
    s32 i = 0;
    mStateMachine.mOwner = (EnemyHockBockBullet*)i;
    mStateMachine.mEnter = (StateMachine<EnemyHockBockBullet>::Enter*)i;
    mStateMachine.mExecute = (StateMachine<EnemyHockBockBullet>::Execute*)i;
    mStateMachine.mExit = (StateMachine<EnemyHockBockBullet>::Exit*)i;
    mParent = (EnemyHockBock*)i;
    copy<2>((void*)mCollideDelegate.mFunction, (void*)data_00696F18);
    mCollideDelegate.mOwner = this;
    s32 v = data_00696F20;
    s32 v2 = data_00696F24;
    mOwnPushFilter.mOwner = this;
    mOwnPushFilter.mFunction[0] = v;
    mOwnPushFilter.mFunction[1] = v2;
    mBounceTimer.mTime = i;
    mBounceTimer.mDuration = i;
    mBounceTimer.mRate = 1.0f;
    mLifeTimer.mDuration = 0xF0;
    mLifeTimer.mTime = i;
    mLifeTimer.mRate = 1.0f;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mMoveDirection.x = sead::Vector3f::zero.x;
    mMoveDirection.y = y;
    mMoveDirection.z = z;
    mHasBounced = i;
    ActorProfile* parentProfile = ActorProfile::get(cActorId_EnemyHockBock);
    mResource = parentProfile->mModelResources[0];
    ActorModel* actorModel = createActorModel(parentProfile, 1, 0, mResource->findModelIndex("HockBock_Body"), i, i);
    mModel = actorModel;
    mEventPlayer.mModel = actorModel;
    mEnemyFlags |= 0x400;
    addModel(mModel, 0xB, -1.0f);
    scale.setMul(sead::Vector3f::ones, 1.3f);
    f32 y2 = scale.y;
    f32 z2 = scale.z;
    mModelScale.x = scale.x;
    mModelScale.y = y2;
    mModelScale.z = z2;
    createAnim(7);
    do {
        addAnim(i, sEnemyHockBockBodyAnimNames[i]);
        i++;
    } while (i < 7);
    startAnim();
    playAnim(0, -1, 0);
    setDirections(param->mAngleY);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyHockBockBullet::enterMove, &EnemyHockBockBullet::executeMove, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyHockBockBullet::enterReaction, &EnemyHockBockBullet::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyHockBockBullet::enterDie, &EnemyHockBockBullet::executeDie, NULL);
    mStateMachine.change(cState_Move);
    Actor* actor = sActorMgr->mTable.findById(param->mParentId);
    if (!actor) {
        mIsDead = true;
    } else {
        EnemyHockBock* enemyHockBock = sead::DynamicCast<EnemyHockBock>(actor);
        mParent = enemyHockBock;
        velocity.setMul(enemyHockBock->mHitDirection, 0.2f);
        mVelocity = velocity;
        mMoveDirection = mVelocity;
        mMoveDirection.y = 0.0f;
        mMoveDirection.normalize();
        EnemyHockBock* parent = mParent;
        parent->mBulletNum++;
    }
    mEnemyFlags &= ~128;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    mPushFilter = (EnemyBaseDelegate*)&mOwnPushFilter;
    setDieKnockBack(2, -1, 0, -1.0f, -1.0f, 0, false, 0x7FFF);
    mStunAnim = 3;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setLaunchAnim(4, -1);
}

EnemyHockBockBullet::~EnemyHockBockBullet()
{

}

void EnemyBase::addModel(ActorModel* model, u8 flags, f32 alpha)
{
    s32 partFlags[1];
    field<u8>(partFlags, 0x0) = flags;
    if (alpha < 0.0f) field<u8>(partFlags, 0x0) = (u8)flags | 4;
    mParts.addModel(model, (u8*)partFlags, alpha);
}
