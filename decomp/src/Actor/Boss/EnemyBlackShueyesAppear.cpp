#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BlackShueyesBallFormation.hpp"
#include "Actor/Boss/BlackShueyesFormationState.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Math/Angle.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

void EnemyBlackShueyes::executeAppearCreateBox()
{
    if (updateRecoverIce()) mStateMachine.change(cState_AppearCreateBall);
    mBossEvent.updateEntry();
}

void EnemyBlackShueyes::enterRecoverMove()
{
    f32 x;
    f32 y;
    f32 x2;
    f32 y2;
    f32 z;
    s32 sBlackShueyesRingSpeed2 = sBlackShueyesRingSpeed;
    mMainBalls.mFormation.mTargetTurnSpeed = sBlackShueyesRingSpeed2;
    mSubBalls.mFormation.mTargetTurnSpeed = sBlackShueyesRingSpeed2;
    setMoveKind(1);
    mMoveCount = 0;
    mTiltsWithGround = true;
    mBoxModel->setScale(0.01f);
    ActorModel* shadowModel = mShadowModel;
    if (shadowModel) shadowModel->setScale(0.01f);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    Rail* moveRail = mMoveRail;
    RailPoint** p = moveRail->mPoints.ptrs();
    if (p && moveRail->mPoints.mPtrNum != 0) {
        RailPoint* p2 = *p;
        if (p2) {
            x = p2->mPosition.x;
            y = p2->mPosition.y;
            mTargetPosition.z = p2->mPosition.z;
            mTargetPosition.x = x;
            mTargetPosition.y = y;
            goto L32;
        }
    }
    x2 = mStartPosition.x;
    y2 = mStartPosition.y;
    z = mStartPosition.z;
    mTargetPosition.z = z;
    mTargetPosition.x = x2;
    mTargetPosition.y = y2;
    mTargetPosition.z = z - 7.0f;
L32:;
    mTargetPosition.y = mStartPosition.y + 3.0f;
    mStep = 2;
    mEnemyFlags &= ~4;
    mParts.enableAttacks(0);
    mEnemyFlags &= ~8;
    mParts.enableBodies(0);
    if (mLife <= 0x60 && !mIsSecondPhase) {
        mIsTriangleAttackNext = true;
        mIsSecondPhase = true;
        mIsTransforming = true;
        setLife(0x60);
    }
    changeAnim(0x11, 8, 0);
    f32 bodyScale = mBodyScale;
    mModelScale.x = bodyScale;
    mModelScale.y = bodyScale;
    mModelScale.z = bodyScale;
    mBounceTimer = 0;
    mIsBounceBig = false;
}

void BlackShueyesBallFormation::exitTriangleAttack(BlackShueyesFormationState nextState, EnemyBlackShueyes* boss)
{
    boss->flashTriangle(mIsMain, 0, false);
}

void EnemyBlackShueyes::flashTriangle(bool isMain, s32 frames, bool isAttack)
{
    if (!isMain) {
        mSubBalls.mTriangleTimer = frames;
        ActorModel* triangleModel = mSubBalls.mTriangleModel;
        if (!isAttack) {
            triangleModel->setMeshVisible(true, 0);
            mSubBalls.mTriangleModel->setMeshVisible(false, 1);
            return;
        }
        triangleModel->setMeshVisible(false, 0);
        mSubBalls.mTriangleModel->setMeshVisible(true, 1);
        return;
    }
    mMainBalls.mTriangleTimer = frames;
    ActorModel* triangleModel2 = mMainBalls.mTriangleModel;
    if (!isAttack) {
        triangleModel2->setMeshVisible(true, 0);
        mMainBalls.mTriangleModel->setMeshVisible(false, 1);
        return;
    }
    triangleModel2->setMeshVisible(false, 0);
    mMainBalls.mTriangleModel->setMeshVisible(true, 1);
}

void EnemyBlackShueyes::executeAppearCreateBall()
{
    if (mTimer != 0) {
        mTimer = 0;
        mBossEvent.setActorsActive(cActorId_ObjBlackShueyesBall);
    }
    BlackShueyesFormationState state = mMainBalls.mFormation.mState;
    if (state != cBlackShueyesFormationState_Appear && state != cBlackShueyesFormationState_Reappear) mStateMachine.change(cState_AppearWait);
    mBossEvent.updateEntry();
}

void EnemyBlackShueyes::exitBodyAttackEd(s32 nextState)
{
    if (nextState != 6) {
        mMainBalls.cancelAttack();
        mSubBalls.cancelAttack();
        return;
    }
    mTiltsWithGround = true;
    mSpinSpeed = 0;
    field<u8>(this, 0xC92) = 0;
    mMainBalls.mFormation.changeState(cBlackShueyesFormationState_Ring, mMainBalls.mOwner);
    mSubBalls.mFormation.changeState(cBlackShueyesFormationState_Ring, mSubBalls.mOwner);
}

void EnemyBlackShueyes::exitBodyAttackSt(s32 nextState)
{
    if (nextState == 8) return;
    if (nextState != 6) {
        mMainBalls.cancelAttack();
        mSubBalls.cancelAttack();
        return;
    }
    mTiltsWithGround = true;
    mSpinSpeed = 0;
    field<u8>(this, 0xC92) = 0;
    mMainBalls.mFormation.changeState(cBlackShueyesFormationState_Ring, mMainBalls.mOwner);
    mSubBalls.mFormation.changeState(cBlackShueyesFormationState_Ring, mSubBalls.mOwner);
}

void EnemyBlackShueyes::enterBodyAttackEd()
{
    mTiltsWithGround = false;
    f32 angle = (f32)(u32)mAngle * 8.381903e-8f;
    f32 targetAngle = (f32)(u32)mTargetAngle * 8.381903e-8f;
    bool isInterrupted = mIsSpinInterrupted;
    s32 v2 = isInterrupted ? 0 : 0x5A;
    f32 spinSpeed = (f32)(u32)mSpinSpeed * 8.381903e-8f;
    f32 turnAngleMin = spinSpeed * (f32)(u32)v2 * 0.5f;
    if (isInterrupted) {
        mBrakeTimer = 0;
        mBrakeStart = 0;
    } else {
        f32 frameNum = (f32)(u32)v2;
        if (!(targetAngle > angle)) targetAngle += 360.0f;
        f32 turnAngle = targetAngle - angle;
        f32 brakeAngle = spinSpeed * 15.0f + spinSpeed * (frameNum - 30.0f);
        while (turnAngle < turnAngleMin) {
            turnAngle += 360.0f;
        }
        mBrakeTimer = 0;
        if (!(turnAngle <= brakeAngle)) {
            mBrakeStart = toInt((turnAngle - brakeAngle) / spinSpeed) + toInt(brakeAngle * 2.0f / spinSpeed - (f32)(u32)v2);
            v2 = degToAngle(spinSpeed * 0.033333335f);
            mBrakeStep = v2;
        } else {
            s32 brakeStart = toInt(turnAngle * 2.0f / spinSpeed - (f32)(u32)v2);
            mBrakeStart = brakeStart;
            v2 = degToAngle(spinSpeed / (f32)(u32)(v2 - brakeStart));
            mBrakeStep = v2;
        }
    }
    mIsSpinInterrupted = false;
}

void EnemyBlackShueyes::enterBodyAttackSt()
{
    f32 x;
    mTiltsWithGround = false;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 angle = mAngle;
    mSpinSpeed = 0;
    mTargetAngle = angle;
    mShotCount = 0;
    changeAnim(0xC, 16, 0);
    mIdleAnim = 0xC;
}

void EnemyBlackShueyes::exitRecoverCreate(s32 nextState)
{
    mEnemyFlags &= ~128;
    changeHitAttr(mBoxHitAttr);
    mFireInvincibleTimer = 0x3C;
}

void EnemyBlackShueyes::enterRecoverCreate()
{
    mTiltsWithGround = true;
    createBalls();
    mTimer = 0;
}

void EnemyBlackShueyes::enterAppearCreateBox()
{
    mEnemyFlags |= 4;
    mParts.enableAttacks(1);
    mEnemyFlags |= 8;
    mParts.enableBodies(1);
    mEnemyFlags &= ~128;
    changeHitAttr(mBoxHitAttr);
    mTiltsWithGround = false;
    mSpinSpeed = 0;
    mTimer = 0x28;
    mStep = 5;
    mBoxModel->setVisible(true);
    mBoxModel->setScale(0.01f);
    ActorModel* shadowModel = mShadowModel;
    if (shadowModel) {
        shadowModel->setVisible(true);
        mShadowModel->setScale(0.01f);
    }
    changeAnim(0xA, 8, 0);
}

void EnemyBlackShueyes::enterAppearCreateBall()
{
    mTiltsWithGround = true;
    createBalls();
    mTimer = 1;
    changeAnim(5, 16, 0);
}
