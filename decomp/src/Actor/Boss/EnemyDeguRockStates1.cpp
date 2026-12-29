#include "Actor/Boss/EnemyDeguRockStates1.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyDeguRock.hpp"
#include "Actor/Boss/EnemyDeguRockStates2.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool EnemyDeguRock::onLavaContact(ContactInfo* contact)
{
    s32 v;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId != cActorId_MojLavaUp) {
            s32 actorId2 = actor->getActorId();
            if (actorId2 == cActorId_MassPotSkull) {
                v = 0;
                return v;
            }
        } else {
            meltLavaUp(contact->mOtherId);
        }
    }
    v = 1;
    return v;
}

void EnemyDeguRock::executeBackStep()
{
    sead::Vector3f toLook;
    sead::Vector3f offset;
    applyGravity(&mVelocity.y, false, getGravity());
    offset.setSub(mStepLookPosition, mPosition);
    toLook = offset;
    s32 lookAngle = angleOf(toLook);
    f32 endFrame = getAnimFrameMax();
    approachIn(&mAngle, lookAngle, toInt(endFrame - getAnimFrame() - 1.0f));
    if ((s32)mStateMachine.mTimer > 0x1C) mStateMachine.change(cState_BackStepAfter);
}

void EnemyDeguRock::executeDieAfter()
{
    if ((s32)mStateMachine.mTimer <= 0xA || !mEvent.updateDie()) return;
    mEnemyFlags |= 0x2000;
    setFlag(1, true);
}

void EnemyDeguRock::exitVibe(s32 next)
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyDeguRock::exitWait(s32 next)
{

}

void EnemyDeguRock::executeHotBlast()
{
    if ((s32)mStateMachine.mTimer > 0x5A) mStateMachine.change(cState_HotBlastAttack);
}

void EnemyDeguRock::enterVibe()
{
    f32 x;
    mEnemyFlags &= ~16;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, 6, 0);
    mCameraShakePhase = 0;
    mCameraShakeSize = 0.07f;
}

void EnemyDeguRock::enterWait()
{
    s32 waitFrames = (s32)getRandom()->getU32(0x28) + 0x14;
    mWaitTimer.mDuration = waitFrames;
    if (waitFrames == 0) {
        mWaitTimer.mRate = 0.0f;
    } else {
        mWaitTimer.mRate = 1.0f / (f32)(u32)waitFrames;
    }
    mWaitTimer.mTime = 0;
    mTargetNeckStretch = 0.0f;
    changeAnim(0xA, 6, 0);
}

void EnemyDeguRock::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_PrepareSideStep) {
        mTargetNeckStretch = 0.0f;
        chaseRate(&mJointCallback.mHeadYaw, 0, 0xB60B60, 0x7FFFFFFF, 0.2f);
    }
    EnemyReaction* reaction = mReaction;
    if ((u8)reaction->mStateMachine.mState == cState_OpeningStart) {
        s16 life = mLife;
        if (life > 0) {
            if (mIsUpper) {
                if ((u8)reaction->mStateMachine.mPrevState == cState_PrepareSideStep) {
                    if (mNeckStretch == 0.0f && checkChance(0x28)) {
                        mStateMachine.change(cState_PrepareBackStep);
                        return;
                    }
                } else if ((u32)mHeadHitNum >= 3) {
                    mStateMachine.change(cState_PrepareCarapaceAttack);
                    unkBC8 = 0;
                    playSE(sead::SafeString("SE_DeguRock_SPIN_START"), NULL);
                    mHeadHitNum = 0;
                    return;
                }
                mStateMachine.change(cState_Wait);
                return;
            }
            if (life <= 0xA0) {
                setMaterialAnimFrame(1.0f);
                setMaterialAnimSpeed(0.0f);
                mStateMachine.change(cState_ToDive);
                mIsUpper = true;
                return;
            }
            AnimRequest request(1, 0xA, false);
            mLavaMaterialAnimator->play(&request);
            mLavaMaterialAnimator->mTracks->mSpeed = 1.0f;
            s32 lowerHitNum = mLowerHitNum;
            if (lowerHitNum != 0 && (lowerHitNum & 1) == 0) {
                mFireTimer.mDuration = 0x258;
                mFireTimer.mRate = 0.0016666667f;
                mFireTimer.mTime = 0;
            }
            startLowerWait(0);
            return;
        }
        sActorMgr->mTable.forEach((void*)&endLavaUp, NULL);
        mStateMachine.change(cState_Die);
    }
}

void EnemyDeguRock::executeSideStep()
{
    sead::Vector3f offset;
    sead::Vector3f toLook;
    applyGravity(&mVelocity.y, false, getGravity());
    offset.setSub(mStepLookPosition, mPosition);
    toLook = offset;
    s32 lookAngle = angleOf(toLook);
    f32 endFrame = getAnimFrameMax();
    approachIn(&mAngle, lookAngle, toInt(endFrame - getAnimFrame() - 1.0f));
    s32 stepTiltPhase = mStepTiltPhase;
    if (stepTiltPhase == 0) {
        if (mJointCallback.mTiltTimer.mTime >= mJointCallback.mTiltTimer.mDuration) {
            f32 tiltFrames = getAnimFrameMax() * 0.39999998f;
            mJointCallback.mStartTilt = mJointCallback.mTilt;
            mJointCallback.mTargetTilt = sEnemyDeguRockLandTilt;
            mJointCallback.mTiltTimer.mDuration = toInt(tiltFrames);
            if (toInt(tiltFrames) == 0) {
                mJointCallback.mTiltTimer.mRate = 0.0f;
            } else {
                mJointCallback.mTiltTimer.mRate = 1.0f / (f32)(u32)toInt(tiltFrames);
            }
            mJointCallback.mTiltCurve = 0;
            mJointCallback.mTiltTimer.mTime = 0;
            mStepTiltPhase = 1;
        }
    } else if (stepTiltPhase == 1 && mJointCallback.mTiltTimer.mDuration <= mJointCallback.mTiltTimer.mTime && isAnimEnd()) {
        mStateMachine.change(cState_SideStepAfter);
    }
    s32 moveAngle = angleOf(mVelocity);
    mJointCallback.updateTilt(moveAngle - mAngle);
}

void EnemyDeguRock::executeTurnStep()
{
    sead::Vector3f offset;
    sead::Vector3f toLook;
    applyGravity(&mVelocity.y, false, getGravity());
    offset.setSub(mStepLookPosition, mPosition);
    toLook = offset;
    s32 lookAngle = angleOf(toLook);
    f32 endFrame = getAnimFrameMax();
    approachIn(&mAngle, lookAngle, toInt(endFrame - getAnimFrame() - 1.0f));
    if (mTurnsInPlace) {
        if (isAnimEnd()) mStateMachine.change(cState_WalkToPlayer);
        return;
    }
    s32 stepTiltPhase = mStepTiltPhase;
    if (stepTiltPhase == 0) {
        if (mJointCallback.mTiltTimer.mTime >= mJointCallback.mTiltTimer.mDuration) {
            f32 tiltFrames = getAnimFrameMax() * 0.39999998f;
            mJointCallback.mStartTilt = mJointCallback.mTilt;
            mJointCallback.mTargetTilt = sEnemyDeguRockLandTilt;
            mJointCallback.mTiltTimer.mDuration = toInt(tiltFrames);
            if (toInt(tiltFrames) == 0) {
                mJointCallback.mTiltTimer.mRate = 0.0f;
            } else {
                mJointCallback.mTiltTimer.mRate = 1.0f / (f32)(u32)toInt(tiltFrames);
            }
            mJointCallback.mTiltCurve = 0;
            mJointCallback.mTiltTimer.mTime = 0;
            mStepTiltPhase = 1;
        }
    } else if (stepTiltPhase == 1 && mJointCallback.mTiltTimer.mDuration <= mJointCallback.mTiltTimer.mTime && isAnimEnd()) {
        mStateMachine.change(cState_TurnStepAfter);
    }
    s32 moveAngle = angleOf(mVelocity);
    mJointCallback.updateTilt(moveAngle - mAngle);
}
