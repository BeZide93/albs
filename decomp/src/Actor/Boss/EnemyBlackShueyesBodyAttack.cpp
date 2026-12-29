#include "Actor/Boss/EnemyBlackShueyesBodyAttack.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BlackShueyesBallFormation.hpp"
#include "Actor/Boss/BlackShueyesBallGroup.hpp"
#include "Actor/Boss/BlackShueyesFormationState.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/EnemyBlackShueyesBoxHit.hpp"
#include "Actor/Boss/EnemyBlackShueyesStates.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjBlackShueyesBall.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyBlackShueyes::executeBodyAttack()
{
    playSE2(sead::SafeString("SE_BlackShueyes_BODY_ATTACK"), NULL);
    if (getAnim() == 0xC) mAngle = mSpinSpeed + mAngle;
    if (mMainBalls.mShotBallNum + mSubBalls.mShotBallNum == 0) mStateMachine.change(cState_BodyAttackEd);
}

void EnemyBlackShueyes::exitAttack(s32 nextState)
{
    if (!mMainBalls.mFormation.mIsActive || mMainBalls.mFormation.mIsDone) {
        BlackShueyesBallFormation* isDone = &mSubBalls.mFormation;
        if (mSubBalls.mFormation.mIsActive) {
            isDone = (BlackShueyesBallFormation*)isDone->mIsDone;
            if (!isDone) goto L11;
        }
        return;
    }
L11:;
    mMainBalls.cancelAttack();
    mSubBalls.cancelAttack();
}

void EnemyBlackShueyes::executeFireEscape()
{
    sead::Vector3f newPosition;
    f32 speedMax;
    f32 acceleration;
    RailPoint* p32;
    f32 x;
    s32 nextPoint;
    s32 prevPoint;
    Rail* moveRail = mMoveRail;
    s32 railPoint = mRailPoint;
    RailPoint** p = moveRail->mPoints.ptrs();
    if (p && (u32)moveRail->mPoints.mPtrNum > (u32)railPoint) {
        RailPoint* p2 = p[railPoint];
        if (p2) {
            turnTo(&p2->mPosition, sBlackShueyesTurnStep << 1, 0.1f);
            f32 distanceX = p2->mPosition.x - mPosition.x;
            f32 distanceZ = p2->mPosition.z - mPosition.z;
            if (distanceX * distanceX + distanceZ * distanceZ >= 4.0f) {
                s32 anim = getAnim();
                if (anim != 0xD) {
                    f32 speed = mSpeed;
                    if (mIsSecondPhase) {
                        speedMax = 0.3f;
                        acceleration = 0.015f;
                    } else {
                        speedMax = 0.2f;
                        acceleration = 0.01f;
                    }
                    f32 escapeSpeedMax = speedMax * 1.5f;
                    if (speed < escapeSpeedMax) {
                        f32 newSpeed = speed + acceleration * 1.5f;
                        mSpeed = newSpeed;
                        if (newSpeed > escapeSpeedMax) newSpeed = escapeSpeedMax;
                        mSpeed = newSpeed;
                    }
                }
                newPosition = mPosition;
                f32 speed2 = mSpeed;
                chaseRate(&newPosition, mTargetPosition, 1.0f, speed2, speed2);
                mVelocity.setSub(newPosition, mPosition);
                return;
            }
            s32 railPoint2 = mRailPoint;
            if (railPoint2 != mGoalPoint) {
                s32 ptrNum = mMoveRail->mPoints.mPtrNum;
                if (railPoint2 == 1) {
                    nextPoint = 2;
                    prevPoint = ptrNum - 1;
                } else {
                    nextPoint = railPoint2 == ptrNum - 1 ? 1 : railPoint2 + 1;
                    prevPoint = railPoint2 - 1;
                }
                s32 prevRailPoint = mPrevRailPoint;
                mPrevRailPoint = railPoint2;
                if (prevRailPoint == prevPoint) {
                    mRailPoint = nextPoint;
                } else {
                    mRailPoint = prevPoint;
                }
                Rail* moveRail2 = mMoveRail;
                s32 railPoint3 = mRailPoint;
                RailPoint** p3 = moveRail2->mPoints.ptrs();
                if (p3 && (u32)moveRail2->mPoints.mPtrNum > (u32)railPoint3) {
                    p32 = p3[railPoint3];
                    goto L41;
                }
            } else {
                mStateMachine.change(cState_Move);
                s32 goalPoint = mGoalPoint;
                mRailPoint = goalPoint;
                Rail* moveRail3 = mMoveRail;
                RailPoint** p4 = moveRail3->mPoints.ptrs();
                if (p4 && (u32)moveRail3->mPoints.mPtrNum > (u32)goalPoint) {
                    p32 = p4[goalPoint];
                    goto L41;
                }
            }
            p32 = NULL;
        L41:;
            f32 x27 = p32->mPosition.x;
            f32 y = p32->mPosition.y;
            mTargetPosition.z = p32->mPosition.z;
            mTargetPosition.x = x27;
            mTargetPosition.y = y;
            mTargetPosition.y = mStartPosition.y + 3.0f;
            return;
        }
    }
    mStateMachine.change(cState_Move);
}

void EnemyBlackShueyes::enterAppear()
{
    f32 x;
    mTiltsWithGround = true;
    mTargetPosition.setAdd(mStartPosition, sBlackShueyesAppearCameraOffset);
    mBossEvent.mEventCameraParam = 0xB;
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mBossEvent.mCameraTarget = &mTargetPosition;
    mBossEvent.startEntry(0x1E, 0x1E);
    mBodyScale = 1.3f;
    mBoxModel->setVisible(false);
    ActorModel* shadowModel = mShadowModel;
    if (shadowModel) shadowModel->setVisible(false);
    mEnemyFlags &= ~2;
    mParts.showShadows(false);
    mPosition.y = mStartPosition.y + 3.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags &= ~0x31;
    mParts.showModels(false);
    mMainBalls.mFormation.mTargetTurnSpeed = sBlackShueyesRingSpeedFast;
}

void EnemyBlackShueyes::enterAttack()
{
    mTiltsWithGround = true;
    mMainBalls.mFormation.changeState(cBlackShueyesFormationState_TriangleAttackStart, mMainBalls.mOwner);
    mTimer = 0x1E;
}

void EnemyBlackShueyes::enterEscape()
{
    f32 x;
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        changeAnim(3, 8, 0);
        s32 v3 = -1;
        mRailPoint = v3;
        mTimer = 0;
        mTiltsWithGround = true;
        mJumpCount = 0;
        s16 life = mLife;
        if (life <= 0x60) {
            if ((f32)life > 64.32f) {
                mRecoverLife = toInt((f32)life * 0.5f);
                goto L3E;
            }
        } else if (life > toInt((f32)(getLifeMax() - 0x60) * 0.67f) + 0x60) {
            v3 = 0x60;
        } else {
            v3 = life - toInt((f32)getLifeMax() * 0.33f);
        }
        mRecoverLife = v3;
    }
L3E:;
    mEnemyFlags |= 128;
    changeHitAttr(mDefaultHitAttr);
}

void EnemyBlackShueyes::executeRecoverIce()
{
    if (updateRecoverIce()) mStateMachine.change(cState_RecoverCreate);
}

void EnemyBlackShueyes::returnBalls(bool isMain)
{
    BlackShueyesBallGroup* r6;
    if (isMain) r6 = &mMainBalls;
    s32 i = 0;
    if (isMain) {
        do {
            Actor* actor4 = sActorMgr->mTable.findById(r6->mBallIds[safeIndex(i, 3)]);
            Actor* actor5 = actor4;
            actor4 = sead::DynamicCast<ObjBlackShueyesBall>(actor4);
            Actor* actor6 = actor4;
            if (actor6) ((ObjBlackShueyesBall*)actor6)->returnToRing();
            i++;
        } while ((u32)i < 3);
        return;
    }
    do {
        Actor* actor = sActorMgr->mTable.findById(mSubBalls.mBallIds[safeIndex(i, 3)]);
        Actor* actor2 = actor;
        actor = sead::DynamicCast<ObjBlackShueyesBall>(actor);
        Actor* actor3 = actor;
        if (actor3) ((ObjBlackShueyesBall*)actor3)->returnToRing();
        i++;
    } while ((u32)i < 3);
}
