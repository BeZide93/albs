#include "Actor/Enemy/EnemyRopa.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays18.hpp"
#include "Types.hpp"

void EnemyRopa::enterWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mWaitLoopNum = (s32)getRandom()->getU32(1) + 1;
    mSpeed = 0.0f;
    changeAnim(0, 0xC, 0);
}

void EnemyRopa::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Wait) {
        mStateMachine.change(mLife <= 0 ? 3 : 0);
        return;
    }
    f32 y = mModelOffset.y;
    mModelOffset.y = y + -y * 0.1f;
}

void EnemyRopa::enterReaction()
{
    s32 tilt = mJointCallback.mTilt;
    mJointCallback.mTargetTilt = 0;
    mJointCallback.mTimer.mDuration = 8;
    mJointCallback.mStartTilt = tilt;
    mJointCallback.mTimer.mRate = 0.125f;
    mJointCallback.mTimer.mTime = 0;
    mJointCallback.mTiltCurve = 0;
}

void EnemyRopa::calc()
{
    bool v = updateDamage();
    if (!v) return;
    s8 state = mStateMachine.mState;
    if (state != 2 && state != 3 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    s32 tiltDirection = mMoveAngle - mAngle;
    u32 time = mJointCallback.mTimer.mTime;
    u32 duration = mJointCallback.mTimer.mDuration;
    if (time < duration) {
        s32 tiltCurve = mJointCallback.mTiltCurve;
        if (tiltCurve == 0) {
            approachIn(&mJointCallback.mTilt, mJointCallback.mTargetTilt, duration - time);
        } else if (tiltCurve == 1) {
            hermiteAngle(&mJointCallback.mTilt, mJointCallback.mStartTilt, mJointCallback.mTargetTilt, 1.0f, 0.0f, (s32)duration == 0 || (s32)time == 0 ? 0.0f : (f32)(u32)time * mJointCallback.mTimer.mRate);
        }
    }
    u32 time2 = mJointCallback.mTimer.mTime;
    if (time2 < mJointCallback.mTimer.mDuration) mJointCallback.mTimer.mTime = (s32)time2 + 1;
    mJointCallback.mTiltDirection = tiltDirection;
    applyGravity(&mVelocity.y, true, getGravity());
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyRopa::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyRopa::executeJump()
{
    s32 newEffect[3];
    s32 nextStep;
    s32 isLanding = 0;
    s32 anim = getAnim();
    if (anim == 1) {
        if (isAnimEnd()) playAnim(2, 0, 0);
    } else if (anim == 2) {
        f32 jumpPhase = (f32)(u32)mJumpTimer.mTime / 35.0f * 2.0f - 1.0f;
        mModelOffset.y = (1.0f - jumpPhase * jumpPhase) * 2.3f;
        f32 speed = mSpeed;
        f32 newSpeed = speed + (0.06f - speed) * 0.5f;
        mSpeed = newSpeed;
        setVelocity(mMoveAngle, newSpeed);
        u32 time = mJumpTimer.mTime;
        if (mJumpTimer.mDuration > time) {
            mJumpTimer.mTime = (s32)time + 1;
        } else if (isOnGround()) {
            xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
            if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), effects, "Land");
            playAnim(3, 2, 0);
            playSE(sead::SafeString("SE_Ropa_LAND"), NULL);
        }
    } else if (anim == 3) {
        isLanding = 1;
        f32 speed2 = mSpeed;
        f32 newSpeed2 = speed2 + -speed2 * 0.5f;
        mSpeed = newSpeed2;
        setVelocity(mMoveAngle, newSpeed2);
        if (isAnimFrame(127.0f) || isAnimEnd()) mStateMachine.change(cState_Jump);
    }
    s32 tiltStep = mTiltStep;
    if (tiltStep == 0) {
        if (mJointCallback.mTimer.mTime < mJointCallback.mTimer.mDuration) return;
        mJointCallback.mStartTilt = mJointCallback.mTilt;
        s32 sEnemyRopaFallTilt2 = sEnemyRopaFallTilt;
        mJointCallback.mTimer.mDuration = 0x23;
        mJointCallback.mTargetTilt = sEnemyRopaFallTilt2;
        mJointCallback.mTimer.mRate = 0.028571429f;
        mJointCallback.mTimer.mTime = 0;
        nextStep = 1;
        mJointCallback.mTiltCurve = 0;
    } else {
        if (tiltStep != 1 || mJointCallback.mTimer.mDuration > mJointCallback.mTimer.mTime || isLanding == 0) return;
        s32 tilt = mJointCallback.mTilt;
        mJointCallback.mTargetTilt = 0;
        mJointCallback.mTimer.mDuration = 0x14;
        mJointCallback.mStartTilt = tilt;
        mJointCallback.mTimer.mRate = 0.05f;
        mJointCallback.mTimer.mTime = 0;
        nextStep = 2;
        mJointCallback.mTiltCurve = 1;
    }
    mTiltStep = nextStep;
}

void EnemyRopa::executeWait()
{
    Actor::getPlayerPosition();
    s32 animLoopNum = getAnimLoopNum();
    if (animLoopNum >= mWaitLoopNum) mStateMachine.change(cState_Jump);
    f32 y = mModelOffset.y;
    mModelOffset.y = y + -y * 0.1f;
}

EnemyRopa::EnemyRopa(ActorParam* param)
    : EnemyBase(param, &sEnemyRopaParam)
{
    mStateMachine.mOwner = NULL;
    mSpeed = 0.0f;
    mBaseChaseRadius = 12.0f;
    mChaseRadius = 12.0f;
    mMoveAngle = 0;
    mJointCallback.mModel = mModel;
    mJointCallback.mOwner = this;
    mJointCallback.mTilt = 0;
    mJointCallback.mStartTilt = 0;
    mJointCallback.mTargetTilt = 0;
    mJointCallback.mTimer.mTime = 0;
    mJointCallback.mTimer.mDuration = 0;
    mJointCallback.mTimer.mRate = 1.0f;
    mJointCallback.mTiltDirection = 0;
    mJointCallback.mJoint = -1;
    mJointCallback.mTiltCurve = 0;
    s32 joint = mJointCallback.mModel->findJoint("skl_root");
    mJointCallback.mJoint = joint;
    H3dBoneTransform* h3dBoneTransform = &mJointCallback.mModel->mSkeletonState->mTransforms[joint];
    h3dBoneTransform->mFlags |= 16;
    mJointCallback.mModel->mJointCallback = &mJointCallback;
    mJumpTimer.mTime = 0;
    mJumpTimer.mDuration = 0;
    mJumpTimer.mRate = 1.0f;
    mWaitLoopNum = 0;
    createAnim(9);
    for (s32 i = 0; i < 9; i++) {
        addAnim(i, sEnemyRopaAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    s16 args = mArgs[1];
    if (args != 0) {
        mBaseChaseRadius = (f32)args;
        mChaseRadius = (f32)args;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyRopa::enterWait, &EnemyRopa::executeWait, NULL);
    mStateMachine.registerState(cState_Jump, "cState_Jump", &EnemyRopa::enterJump, &EnemyRopa::executeJump, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyRopa::enterReaction, &EnemyRopa::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyRopa::enterDie, &EnemyRopa::executeDie, NULL);
    mStateMachine.change(cState_Wait);
    mEnemyFlags |= 0x8000;
    setExtraSphere(&sEnemyRopaSphereOffset, 0, 0.5f);
    setKnockBackAnim(4, -1, 0x7FFF);
    setDieKnockBack(5, 6, -1, 0.22f, 0.025f, 0x1C, false, 0x7FFF);
    setLaunchAnim(7, -1);
    mStunAnim = 8;
    mFloatsWhileStunned = false;
    mStunSwing = 0xFF;
    setFallAnim(7);
}

EnemyRopa::~EnemyRopa()
{

}

s32 EnemyBase::getAnimLoopNum()
{
    Animator* anim = mAnim;
    if (anim) anim = (Animator*)anim->mTracks->mLoopNum;
    return (s32)anim;
}
