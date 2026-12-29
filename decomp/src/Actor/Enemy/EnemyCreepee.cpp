#include "Actor/Enemy/EnemyCreepee.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void EnemyCreepee::calc()
{
    f32 scale = 1.0f;
    f32 heightRate = (mPosition.y - mBaseHeight) * 0.22222222f;
    if (heightRate < 0.0f) {
        heightRate = 0.0f;
    } else if (heightRate > 1.0f) {
        heightRate = scale;
    }
    if (!(heightRate <= 0.0f)) scale = heightRate >= 1.0f ? 1.3f : scale + 0.29999995f * heightRate;
    mScale = scale;
    mBobPhase += 0x2222222;
    s32 state = updateDamage();
    if (state != 0) {
        s8 state2 = mStateMachine.mState;
        if (state2 != 7 && state2 != 8 && !isTouchingPlayer() && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        move();
        updateCollision();
        updateModel(NULL, 0);
        state = mStateMachine.mState;
        if (state != 0 && state != 6 && state != 8) setPlayerLook(2, 10.0f);
    }
}

void EnemyCreepee::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyCreepee::executeWait()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 bobPhase = mBobPhase;
    f32* p = &sSinCosTable[((u32)bobPhase >> 0x18) * 4];
    mVelocity.y = (*p + p[1] * ((f32)(u32)(bobPhase & 0xFFFFFF) * 5.9604645e-8f)) * 0.02f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 heightDifference = playerPosition->y - mStartPosition.y;
    if (!(heightDifference > 0.0f)) heightDifference = -heightDifference;
    if (heightDifference < 3.0f) {
        f32 toPlayerX = playerPosition->x - mPosition.x;
        f32 toPlayerZ = playerPosition->z - mPosition.z;
        if (toPlayerX * toPlayerX + toPlayerZ * toPlayerZ <= 42.25f) mStateMachine.change(cState_Chase);
    }
}

EnemyCreepee::EnemyCreepee(ActorParam* param)
    : EnemyBase(param, param->getActorId() == cActorId_EnemyCreepee ? &sEnemyCreepeeParam : &sEnemyIceCreepeeParam)
{
    mStateMachine.mOwner = NULL;
    mSpeedPhase = 0;
    mBobPhase = 0;
    mDistancePhase = 0;
    mSpeed = 0.05f;
    mBaseHeight = 0.0f;
    mChaseTimer.mDuration = 0xFFFF;
    mChaseTimer.mRate = 0.000015259022f;
    mChaseTimer.mTime = 0;
    mMouthJoint = -1;
    mIsClockwise = false;
    f32 z = param->mPosition.z;
    f32 x = param->mPosition.x;
    f32 x2 = param->mPosition.y + 5.0f;
    mPrevPosition.x = x;
    mPrevPosition.y = x2;
    mPrevPosition.z = z;
    mPosition.x = x;
    mPosition.y = x2;
    mPosition.z = z;
    mModelScale.x = 0.9f;
    mModelScale.y = 0.9f;
    mModelScale.z = 0.9f;
    createAnim(5);
    for (s32 i = 0; i < 5; i++) {
        addAnim(i, sEnemyCreepeeAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mAttackOffset = sead::Vector3f::zero;
    mBodyOffset = sead::Vector3f::zero;
    mBaseHeight = param->mPosition.y + 0.5f;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyCreepee::enterWait, &EnemyCreepee::executeWait, NULL);
    mStateMachine.registerState(cState_Chase, "cState_Chase", &EnemyCreepee::enterChase, &EnemyCreepee::executeChase, NULL);
    mStateMachine.registerState(cState_AttackSt, "cState_AttackSt", &EnemyCreepee::enterAttackSt, &EnemyCreepee::executeAttackSt, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &EnemyCreepee::enterAttack, &EnemyCreepee::executeAttack, NULL);
    mStateMachine.registerState(cState_AttackWait, "cState_AttackWait", &EnemyCreepee::enterAttackWait, &EnemyCreepee::executeAttackWait, NULL);
    mStateMachine.registerState(cState_Hovering, "cState_Hovering", &EnemyCreepee::enterHovering, &EnemyCreepee::executeHovering, &EnemyCreepee::exitHovering);
    mStateMachine.registerState(cState_GoHome, "cState_GoHome", &EnemyCreepee::enterGoHome, &EnemyCreepee::executeGoHome, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyCreepee::enterReaction, &EnemyCreepee::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyCreepee::enterDie, &EnemyCreepee::executeDie, NULL);
    mStateMachine.change(cState_Wait);
    setMoveKind(2);
    disableCodes5And6();
    mBodyMask |= 0x800;
    setKnockBackAnim(3, -1, 0x7FFF);
    setKnockBackAnimBlend(0);
    setDieKnockBack(3, -1, 0, -1.0f, -1.0f, -1, false, 0x7FFF);
    setDieAnimBlend(0);
    mStunAnim = 4;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    s32 v19 = mModel->findJoint("mouth");
    if (v19 - 0xFF00 != 0xFF) mMouthJoint = v19;
}

EnemyCreepee::~EnemyCreepee()
{

}
