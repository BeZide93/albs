#include "Actor/Enemy/EnemyFunguinParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyFunguin.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays19.hpp"
#include "Types.hpp"

void EnemyFunguin::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    PlayerMgr* isBig = (PlayerMgr*)mIsBig;
    s8 kind = damage->mKind;
    if ((u32)(s32)isBig == (u32)1) {
        isBig = sPlayerMgr;
        if (kind == 5) {
            isBig->startSwordRecoil(false, 0.3f);
            return;
        }
        if (kind == 8) isBig->startHammerRecoil(0.3f);
    }
}

EnemyReactionKind EnemyFunguin::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 v6;
    if (mIsBig == 1 && mLife > 0) {
        if (reaction != cRT_AttackBack) {
            if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) goto L35;
            if ((u8)mStateMachine.mState != cState_SlipMd || (u8)damage->mKind != 5) {
                v6 = 0xE;
                return (EnemyReactionKind)v6;
            }
            sPlayerMgr->startSwordRecoil(&mPosition, false, 0.3f);
            showHit(mHit, 0xC, 1, 1);
            s32 v5 = *sPlayerMgr->mPlayerAngle - (mAngle + (s32)(s32)0x80000000);
            if ((u32)(v5 + 0x3FFFFFFF) < 0x7FFFFFFF) {
                s32 angle = mAngle;
                mIsReflected = true;
                mReflectedAngle = v5 + angle + v5 + (s32)(s32)0x80000000;
            }
        }
        v6 = 0;
        return (EnemyReactionKind)v6;
    }
L35:;
    if (reaction == cRT_HammerFlatDie) {
        s8 state = mStateMachine.mState;
        if (state == 5 || state == 6 || state == 7) {
            mStunAnim = 9;
            mStunSwing = 0xFF;
            mFloatsWhileStunned = false;
        }
    }
    mStatus |= 128;
    return reaction;
}

void EnemyFunguin::calc()
{
    if (!mIsVariationSet) {
        mIsVariationSet = true;
        if (mIsBig == 1) {
            mEventPlayer.setVariation(1);
        } else {
            mEventPlayer.setVariation(0);
        }
    }
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 8 && state != 9 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    applyGravity(&mVelocity.y, true, getGravity());
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyFunguin::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyFunguin::executeRun()
{
    f32 speed = mSpeed;
    if (speed < 0.08f) mSpeed = speed + 0.001f;
    chaseRate(&mAngle, getAngleToPlayer(), 0xB60B60, 0x7FFFFFFF, 0.05f);
    setVelocity(mAngle, mSpeed);
    if ((s32)mStateMachine.mTimer >= 0x28) mStateMachine.change(cState_SlipSt);
}

bool EnemyFunguin::onCollide(ContactInfo* contact)
{
    s32 wallAngle;
    if ((u8)mStateMachine.mState == cState_SlipMd) {
        f32 y = contact->mNormal.y;
        if (!(y > 0.0f)) y = -y;
        if (y < 0.4f) {
            f32 z = contact->mNormal.z;
            f32 x = contact->mNormal.x;
            if (z == 0.0f && x == 0.0f) {
                wallAngle = 0;
            } else if (!(z >= 0.0f)) {
                if (!(x >= 0.0f)) {
                    if (!(z <= x)) {
                        wallAngle = (s32)(s32)0xC0000000 - atanTable(z / x);
                    } else {
                        wallAngle = atanTable(x / z) + (s32)(s32)0x80000000;
                    }
                } else if (!(-z >= x)) {
                    wallAngle = atanTable(-z / x) + 0x40000000;
                } else {
                    wallAngle = (s32)(s32)0x80000000 - atanTable(x / -z);
                }
            } else if (!(x >= 0.0f)) {
                if (!(z >= -x)) {
                    wallAngle = atanTable(z / -x) + (s32)(s32)0xC0000000;
                } else {
                    wallAngle = -atanTable(-x / z);
                }
            } else if (!(z >= x)) {
                wallAngle = 0x40000000 - atanTable(z / x);
            } else {
                wallAngle = atanTable(x / z);
            }
            s32 angleToWall = wallAngle - (mAngle + (s32)(s32)0x80000000);
            if ((u32)(angleToWall + 0x3FFFFFFF) < 0x7FFFFFFF) {
                s32 reflectedAngle = mAngle + angleToWall + angleToWall + (s32)(s32)0x80000000;
                mIsReflected = true;
                mReflectedAngle = reflectedAngle;
            }
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyFunguin::executeHide()
{
    f32 heightDifference = sPlayerMgr->mPlayerPosition->y - mPosition.y;
    if (heightDifference > 10.0f) return;
    if (heightDifference < -10.0f) return;
    mStateMachine.change(cState_Switch);
}

void EnemyFunguin::executeWait()
{
    if ((s32)mStateMachine.mTimer < 0x14) {
        if (mHidesOnOtherLevel) {
            f32 heightDifference = sPlayerMgr->mPlayerPosition->y - mPosition.y;
            if (heightDifference > 10.0f || heightDifference < -10.0f) mStateMachine.change(cState_Hide);
        }
    } else {
        mStateMachine.change(cState_Walk);
    }
}

void EnemyFunguin::executeWalk()
{
    f32 speed = mSpeed;
    if (speed < 0.04f) mSpeed = speed + 0.001f;
    chaseRate(&mAngle, getAngleToPlayer(), 0xB60B60, 0x7FFFFFFF, 0.05f);
    setVelocity(mAngle, mSpeed);
    if ((s32)mStateMachine.mTimer >= 0x3C) mStateMachine.change(cState_Run);
}

EnemyFunguin::EnemyFunguin(ActorParam* param)
    : EnemyBase(param, &sEnemyFunguinParam),
      mCollideDelegate(this, &EnemyFunguin::onCollide),
      mSpeed(0.0f),
      mReflectedAngle(0),
      mSlideAngle(0),
      mIsReflected(false),
      mIsBig(false),
      mHidesOnOtherLevel(false),
      mIsVariationSet(false)
{
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;

    createAnim(14);
    for (s32 i = 0; i < 14; i++) addAnim(i, sEnemyFunguinAnimNames[i]);
    startAnim();

    mStateMachine.initialize(this, 10);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 10;
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyFunguin::enterHide, &EnemyFunguin::executeHide, &EnemyFunguin::exitHide);
    mStateMachine.registerState(cState_Switch, "cState_Switch", &EnemyFunguin::enterSwitch, &EnemyFunguin::executeSwitch, &EnemyFunguin::exitSwitch);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyFunguin::enterWait, &EnemyFunguin::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyFunguin::enterWalk, &EnemyFunguin::executeWalk, NULL);
    mStateMachine.registerState(cState_Run, "cState_Run", &EnemyFunguin::enterRun, &EnemyFunguin::executeRun, NULL);
    mStateMachine.registerState(cState_SlipSt, "cState_SlipSt", &EnemyFunguin::enterSlipSt, &EnemyFunguin::executeSlipSt, NULL);
    mStateMachine.registerState(cState_SlipMd, "cState_SlipMd", &EnemyFunguin::enterSlipMd, &EnemyFunguin::executeSlipMd, NULL);
    mStateMachine.registerState(cState_SlipEd, "cState_SlipEd", &EnemyFunguin::enterSlipEd, &EnemyFunguin::executeSlipEd, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyFunguin::enterReaction, &EnemyFunguin::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyFunguin::enterDie, &EnemyFunguin::executeDie, NULL);

    if (mFlagNums[0] != 0) {
        if (param->mArgs[3] != 0) {
            mHidesOnOtherLevel = true;
            mStateMachine.change(cState_Hide);
        } else {
            mStateMachine.change(cState_Switch);
        }
    } else {
        switch (param->mArgs[1]) {
        case 1:
            mAngle = 0xC0000000;
            mStateMachine.change(cState_SlipSt);
            break;
        case 2:
            mAngle = 0x40000000;
            mStateMachine.change(cState_SlipSt);
            break;
        case 3:
            mAngle = 0x80000000;
            mStateMachine.change(cState_SlipSt);
            break;
        case 4:
            mAngle = 0;
            mStateMachine.change(cState_SlipSt);
            break;
        default:
            mStateMachine.change(cState_Wait);
            break;
        }
    }

    setExtraSphere(&sEnemyFunguinExtraOffset, 0, 0.6f);
    if (param->mArgs[2] == 1) {
        mModelScale.x = mModelScale.y = mModelScale.z = 1.9f;
        mAttackSize.x = mAttackSize.y = mAttackSize.z = 1.9f;
        mBodySize.x = mBodySize.y = mBodySize.z = 1.9f;
        setExtraSphere(&sEnemyFunguinExtraOffset, 0, 1.0f);
        setLife((s32)(getLifeMax() * 7.5));
        mIsBig = true;
    }
    updateModel(NULL, 0);
    mEnemyFlags |= 0x8000;
    setKnockBackAnim(mIsBig ? 4 : 3, -1, 0x7FFF);
    setDieKnockBack(1, 2, -1, mIsBig ? 0.2f : 0.28f, 0.03f, 20, false, 0x7FFF);
    setLaunchAnim(12, -1);
    setFallAnim(12);
    mStunAnim = 13;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
}

EnemyFunguin::~EnemyFunguin()
{

}

bool PlayerMgr::startHammerRecoil(f32 speed)
{
    return mStateMgr->startHammerRecoil(speed);
}
