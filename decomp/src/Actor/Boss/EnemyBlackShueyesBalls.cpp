#include "Actor/Boss/EnemyBlackShueyesBalls.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/BlackShueyesBallEffect.hpp"
#include "Actor/Boss/BlackShueyesBallFormation.hpp"
#include "Actor/Boss/BlackShueyesBallGroup.hpp"
#include "Actor/Boss/BlackShueyesFormationState.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjBlackShueyesBall.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "Types.hpp"

void EnemyBlackShueyes::createBalls()
{
    s32 i = 0;
    s32 firstBall = mMainBalls.mIsMain ? 0 : 3;
    s32 v2 = i;
    do {
        mMainBalls.mBallIds[safeIndex(i, 3)] = v2;
        ObjBlackShueyesBall::create(i + firstBall, mMainBalls.mOwner, mMainBalls.mIsMain, false);
        i++;
    } while ((u32)i < 3);
    mMainBalls.mFormation.changeState(cBlackShueyesFormationState_Appear, mMainBalls.mOwner);
    if (mIsSecondPhase) {
        bool isTransforming = mIsTransforming;
        s32 firstSubBall = mSubBalls.mIsMain ? 0 : 3;
        for (s32 j = 0; (u32)j < 3; j++) {
            mSubBalls.mBallIds[safeIndex(j, 3)] = v2;
            ObjBlackShueyesBall::create(j + firstSubBall, mSubBalls.mOwner, mSubBalls.mIsMain, isTransforming);
        }
        EnemyBlackShueyes* owner = mSubBalls.mOwner;
        if (!isTransforming) {
            mSubBalls.mFormation.changeState(cBlackShueyesFormationState_Appear, owner);
        } else {
            mSubBalls.mFormation.changeState(cBlackShueyesFormationState_Reappear, owner);
        }
        mIsTransforming = v2;
    }
}

void EnemyBlackShueyes::executeAppear()
{
    f32 x = (f32)(s32)mStateMachine.mTimer;
    if (x <= 120.0f) {
        if (bits(x) == 0x42F00000) {
            mEnemyFlags |= 1;
            mParts.showModels(true);
            changeAnim(16, 0, 0);
        }
    } else if (isAnimEnd()) {
        mStateMachine.change(cState_AppearCreateBox);
    }
    mBossEvent.updateEntry();
}

void EnemyBlackShueyes::executeAttack()
{
    s32 timer = mTimer;
    if (timer == 0) {
        if ((!mMainBalls.mFormation.mIsActive || mMainBalls.mFormation.mIsDone) && (!mSubBalls.mFormation.mIsActive || mSubBalls.mFormation.mIsDone)) mStateMachine.change(cState_AttackEd);
    } else {
        mTimer = timer - 1;
        if (timer == 1) mSubBalls.mFormation.changeState(cBlackShueyesFormationState_TriangleAttackStart, mSubBalls.mOwner);
    }
}

void EnemyBlackShueyes::executeEscape()
{
    f32 x;
    s32 anim = getAnim();
    if (anim == 0) {
        if (isAnimEnd()) {
            changeAnim(1, 1, 0);
            s32 angleTo = getAngleTo(&mPosition, &mTargetPosition, mAngle);
            mTargetAngle = angleTo;
            makeVector(&mVelocity, angleTo, 0.13f);
            playSE(sead::SafeString("SE_BlackShueyes_ESCAPE_JUMP"), NULL);
        }
    } else if (anim == 1) {
        chaseRate(&mAngle, mTargetAngle, 0xB60B60, sBlackShueyesEscapeTurnMax, 0.5f);
        if (isAnimEnd()) {
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            changeAnim(2, 1, 0);
        }
    } else if (anim == 2) {
        if (isAnimEnd()) changeAnim(3, 8, 0);
    } else {
        if (anim != 3) changeAnim(3, 8, 0);
        mTimer++;
        s32 jumpCount = mJumpCount + 1;
        mJumpCount = jumpCount;
        if ((u32)jumpCount <= 8) {
            if (findEscapePoint()) {
                changeAnim(0, 0, 0);
                mTimer = 0;
            }
        } else if (mHasShownRecoverEvent && (mIsSecondPhase || mLife > 0x60)) {
            mStateMachine.change(cState_RecoverMove);
        } else {
            mStep = 1;
        }
        s16 life = mLife;
        if (life <= mRecoverLife) {
            if (mHasShownRecoverEvent && (mIsSecondPhase || life > 0x60)) {
                mStateMachine.change(cState_RecoverMove);
                return;
            }
            mStep = 1;
        }
    }
}

void BlackShueyesBallFormation::enterLineUp(EnemyBlackShueyes* boss)
{
    boss->setBallEffect(mIsMain, cBlackShueyesBallEffect_Attack);
}

void EnemyBlackShueyes::setBallEffect(bool isMain, BlackShueyesBallEffect kind)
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
            if (actor6) ((ObjBlackShueyesBall*)actor6)->setEffect((BlackShueyesBallEffect)(u8)kind);
            i++;
        } while ((u32)i < 3);
        return;
    }
    do {
        Actor* actor = sActorMgr->mTable.findById(mSubBalls.mBallIds[safeIndex(i, 3)]);
        Actor* actor2 = actor;
        actor = sead::DynamicCast<ObjBlackShueyesBall>(actor);
        Actor* actor3 = actor;
        if (actor3) ((ObjBlackShueyesBall*)actor3)->setEffect((BlackShueyesBallEffect)(u8)kind);
        i++;
    } while ((u32)i < 3);
}
