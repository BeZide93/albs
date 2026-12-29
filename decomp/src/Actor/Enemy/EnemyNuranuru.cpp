#include "Actor/Enemy/EnemyNuranuru.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Effect/Emitter.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_00698344;
extern s32 data_00698348;

void EnemyNuranuru::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    f32 x;
    if ((u32)((u8)reaction - 0x15) > 7) return;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mAngleSpeed = 0;
    playAnim(5, -1, 0);
}

void EnemyNuranuru::calc()
{
    sead::Vector3f backward;
    sead::Vector3f shadowOffset;
    f32 x;
    f32 y;
    f32 z;
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 3 && state != 4 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    stopFall(&mVelocity.y);
    updateDirections();
    f32 x24 = -mForward.y;
    f32 x25 = -mForward.z;
    backward.x = -mForward.x;
    backward.y = x24;
    backward.z = x25;
    shadowOffset.setMul(backward, 0.3f);
    y = shadowOffset.y;
    z = shadowOffset.z;
    mShadowOffset.x = shadowOffset.x;
    mShadowOffset.y = y;
    mShadowOffset.z = z;
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyNuranuru::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyNuranuru::onCollide(ContactInfo* contact)
{
    if (mStateMachine.mState == cState_Walk) {
        updateDirections();
        if (mTurnWaitTimer.mTime < mTurnWaitTimer.mDuration) {
            mTurnWaitTimer.mTime++;
        } else if (mForward.x * contact->mNormal.x + mForward.y * contact->mNormal.y + mForward.z * contact->mNormal.z < -0.95f) {
            // Straight into a wall: on to any of the other three directions.
            u32 angle = (mDirection << 30) + 0x40000000 + getRandom()->getU32(0x80000000);
            mDirection = (angle + 0x20000000) >> 30;
            makeVector(&mDirectionVector, mDirection << 30, 1.0f);
            mDirectionVector.y = 0.0f;
            mDirectionVector.normalize();
            mTurnWaitTimer.start(120);
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyNuranuru::executeWait()
{
    s32 nextState;
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        if (checkChance(0x46)) {
            nextState = 2;
        } else {
            nextState = 1;
        }
        mStateMachine.change(nextState);
    }
}

void EnemyNuranuru::executeWalk()
{
    sead::Vector3f vector;
    sead::Vector3f acceleration;
    f32 x;
    mAngleSpeed = toInt((f32)((mDirection << 0x1E) - mAngle) * 0.1f);
    acceleration.setMul(mDirectionVector, 0.005f);
    vector = acceleration;
    mVelocity.setAdd(mVelocity, vector);
    applyGravity(&mVelocity.y, true, getGravity());
    f32 velocityX = mVelocity.x;
    f32 velocityZ = mVelocity.z;
    f32 speed = __builtin_sqrtf(velocityX * velocityX + velocityZ * velocityZ);
    if (speed > 0.0f && speed > 0.025f) mVelocity.setMul(mVelocity, 0.025f / speed);
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Wait);
    }
}

EnemyNuranuru::EnemyNuranuru(ActorParam* param)
    : EnemyBase(param, &sEnemyNuranuruParam)
{
    mStateMachine.mOwner = NULL;
    mDirection = 4;
    mDirectionVector = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mStepTarget.z = sead::Vector3f::zero.z;
    mStepTarget.x = x;
    mStepTarget.y = y;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mTurnWaitTimer.mTime = 0;
    mTurnWaitTimer.mDuration = 0;
    mTurnWaitTimer.mRate = 1.0f;
    mStepTimer.mTime = 0;
    mStepTimer.mDuration = 0;
    mStepTimer.mRate = 1.0f;
    s32 v = data_00698344;
    s32 v2 = data_00698348;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v;
    mCollideDelegate.mFunction[1] = v2;
    createAnim(8);
    for (s32 i = 0; i < 8; i++) {
        addAnim(i, sEnemyNuranuruAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyNuranuru::enterWait, &EnemyNuranuru::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyNuranuru::enterWalk, &EnemyNuranuru::executeWalk, NULL);
    mStateMachine.registerState(cState_CreateBomb, "cState_CreateBomb", &EnemyNuranuru::enterCreateBomb, &EnemyNuranuru::executeCreateBomb, &EnemyNuranuru::exitCreateBomb);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyNuranuru::enterReaction, &EnemyNuranuru::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyNuranuru::enterDie, &EnemyNuranuru::executeDie, NULL);
    mStateMachine.change(cState_Walk);
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    mEnemyFlags |= 0x8000;
    setKnockBackAnim(4, -1, 0x7FFF);
    setLaunchAnim(5, -1);
    mStunAnim = 6;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setDieKnockBack(7, -1, -1, -1.0f, -1.0f, -1, false, 0x7FFF);
}

EnemyNuranuru::~EnemyNuranuru()
{

}
