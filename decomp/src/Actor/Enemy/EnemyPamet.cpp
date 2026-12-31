#include "Actor/Enemy/EnemyPametParts.hpp"

#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPamet.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_0069858C;
extern s32 data_00698590;

void EnemyPamet::onBound()
{
    if (mHitAttr != mLyingHitAttr) {
        playSE(sead::SafeString("SE_Pamet_LAND_FOOTS"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_Pamet_LAND_SHELL"), NULL);
}

void EnemyPamet::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    HitAttr* defaultHitAttr = mDefaultHitAttr;
    if (mHitAttr != defaultHitAttr) {
        if (reaction == cRT_TornadoFreeze) {
            changeHitAttr(defaultHitAttr);
            playAnim(4, -1, 0);
            return;
        }
        if (damage->isFire()) setLaunchAnim(6, 0);
    } else if (reaction == cRT_TornadoFreeze || damage->isFire() || (u8)damage->mKind == 0xF) {
        changeHitAttr(mLyingHitAttr);
        setShapeAttribute(mBodyShape, 0, 0, 1);
        setShapeAttribute(mBody2Shape, 0, 0, 1);
        playAnim(1, -1, 0);
    }
}

// A shock wave turns the Pamet over, or back when it lies already.
EnemyReactionKind EnemyPamet::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 result;
    s8 state = mStateMachine.mState;
    s8 kind = damage->mKind;
    s32 enemyFlags = mEnemyFlags;
    s32 v = 0xA;
    if (reaction != v) v = 8;
    if (reaction == v) {
        mEnemyFlags = enemyFlags | 0x80000;
        if (state != 0 && (state != 5 || mHitAttr != mDefaultHitAttr)) {
            mStunAnim = 8;
            mStunSwing = -1;
            mFloatsWhileStunned = false;
            goto L2B;
        }
        mStunAnim = 7;
        mStunSwing = -1;
        mFloatsWhileStunned = false;
    } else {
        mEnemyFlags = enemyFlags & ~0x80000;
        mStunAnim = -1;
        mStunSwing = -1;
        mFloatsWhileStunned = false;
        if (kind == 0xC) {
            if (mHitAttr != mDefaultHitAttr) {
                mStateMachine.change(cState_Return);
                mHit->clear();
                goto L41;
            }
            mStateMachine.change(cState_Lie);
            mHit->clear();
            goto L41;
        }
    }
    if (state == 0) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (kind == 5) {
            sPlayerMgr2->startSwordRecoil(&mPosition, false, 0.5f);
        } else {
            if (kind != 0xE) {
                if (!damage->isFire()) goto L4F;
                result = 0xB;
                return (EnemyReactionKind)result;
            }
            sPlayerMgr2->startSwordRecoil(&mPosition, false, 0.5f);
            playReflectSound(kind, 0);
        }
        return cRT_SmallKnockBack;
    }
L2B:;
    if (state != 4) goto L4F;
L41:;
    result = 0;
    return (EnemyReactionKind)result;
L4F:;
    mStatus |= 128;
    return reaction;
}

void EnemyPamet::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 5 && state != 6 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyPamet::executeDie()
{
    setAnimSpeed(getAnimSpeed() * 0.9f);
    if ((s32)mStateMachine.mTimer > 0xA) mEnemyFlags |= 0x1000;
}

void EnemyPamet::executeLie()
{
    f32 y;
    shrinkCollision();
    mVelocity.y -= 0.01f;
    f32 jumpHeight = mJumpHeight;
    y = mPosition.y;
    mScale = 1.0f + (y - jumpHeight) * 0.4f;
    if (!(y < jumpHeight) || !tryFall(0, NULL, false, 0)) {
        if (isAnimEnd() && isOnGround()) {
            mStateMachine.change(cState_Struggle);
            playSE(sead::SafeString("SE_Pamet_LAND_SHELL"), NULL);
        }
    } else {
        mStateMachine.change(cState_Reaction);
    }
}

bool EnemyPamet::onCollide(ContactInfo* contact)
{
    sead::Vector3f forward;
    u16 attribute = contact->mAttribute;
    if (passesWhenSmall(attribute & 0x1F, (u32)(attribute & 0x7E0) >> 5)) return false;
    mIsWallAhead = false;
    f32 upDot = contact->mNormal.x * sead::Vector3f::ey.x + contact->mNormal.y * flt((s32)data_007A9240) + contact->mNormal.z * flt((s32)data_007A9244);
    if (!(upDot > 0.0f)) upDot = -upDot;
    if (upDot < 0.5f) {
        forward = *&sead::Vector3f::ez;
        rotateY(&forward, mAngle);
        if (contact->mNormal.x * forward.x + contact->mNormal.y * forward.y + contact->mNormal.z * forward.z < -0.707f) mIsWallAhead = true;
    }
    return EnemyBase::onCollide(contact);
}

void EnemyPamet::executeWalk()
{
    s32 keepsTarget;
    s32 newAngle;
    s32 walkStep = mWalkStep;
    f32 speed = 0.0f;
    if (walkStep == 0) {
        speed = 0.02f;
        if ((s32)mStateMachine.mTimer > 0x1E) {
            sead::Vector3f* target = mTarget;
            if (!target) {
                if (mIsWallAhead || getRandom()->getU32(0x64) < 5) {
                    do {
                        newAngle = getRandom()->getU32(4) << 0x1E;
                    } while (newAngle == mTargetAngle);
                    mTargetAngle = newAngle;
                    mWalkStep++;
                }
            } else {
                f32 toTargetX = target->x - mPosition.x;
                s32 direction = 0;
                f32 toTargetZ = target->z - mPosition.z;
                f32 x4 = toTargetX;
                if (!(toTargetX > 0.0f)) x4 = -x4;
                f32 x5 = toTargetZ;
                if (!(toTargetZ > 0.0f)) x5 = -x5;
                if (!(x4 > x5)) {
                    if (!(toTargetZ > 0.0f)) direction = (s32)(s32)0x80000000;
                } else {
                    direction = (s32)(toTargetX > 0.0f ? (void*)0x40000000 : (void*)(s32)0xC0000000);
                }
                if (direction != mAngle) {
                    mWalkStep = 1;
                    mTargetAngle = direction;
                }
            }
        }
    } else if (walkStep == 1) {
        speed = 0.02f;
        bool isDone = chase(&mAngle, mTargetAngle, sEnemyPametTurnStep);
        if (isDone) {
            mWalkStep = 0;
            mStateMachine.mTimer = 0;
        }
    }
    makeVector(&mVelocity, mAngle, speed);
    f32 speedY = mVelocity.y - 0.02f;
    if (speedY < -0.2f) speedY = -0.2f;
    mVelocity.y = speedY;
    stopFall(&mVelocity.y);
    sead::Vector3f* target2 = mTarget;
    if (!target2) {
        bool isPlayerNear = isPlayerInRange(6.0f, 0.0f);
        if (isPlayerNear) {
            mTarget = EnemyBase::getPlayerPosition();
            return;
        }
        f32 homeX = mStartPosition.x - mPosition.x;
        f32 homeZ = mStartPosition.z - mPosition.z;
        if (homeX * homeX + homeZ * homeZ > 64.0f) mTarget = &mStartPosition;
        return;
    }
    if (target2 != &mStartPosition) {
        keepsTarget = isPlayerInRange(9.0f, 0.0f);
        if (keepsTarget != 0) return;
    } else {
        f32 targetX = target2->x - mPosition.x;
        f32 targetZ = target2->z - mPosition.z;
        keepsTarget = bits(targetX * targetX + targetZ * targetZ);
        if (keepsTarget >= 0x42000000) return;
    }
    mTarget = NULL;
}

EnemyPamet::EnemyPamet(ActorParam* param)
    : EnemyBase(param, &sEnemyPametParam)
{
    mStateMachine.mOwner = NULL;
    mLyingHitAttr = NULL;
    s32 v2 = data_0069858C;
    s32 v = data_00698590;
    mOwnCollisionDelegate.mOwner = this;
    mOwnCollisionDelegate.mFunction[0] = v2;
    mOwnCollisionDelegate.mFunction[1] = v;
    mTargetAngle = 0;
    mTarget = NULL;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mWalkStep = 0;
    unk8FC.x = x;
    unk8FC.y = y;
    unk8FC.z = z;
    mJumpHeight = 0.0f;
    mIsWallAhead = false;
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    createAnim(9);
    for (s32 i = 0; i < 9; i++) {
        addAnim(i, sEnemyPametAnimNames[i]);
    }
    startAnim();
    mLyingHitAttr = getHitAttr(1);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyPamet::enterWalk, &EnemyPamet::executeWalk, NULL);
    mStateMachine.registerState(cState_Lie, "cState_Lie", &EnemyPamet::enterLie, &EnemyPamet::executeLie, &EnemyPamet::exitLie);
    mStateMachine.registerState(cState_Struggle, "cState_Struggle", &EnemyPamet::enterStruggle, &EnemyPamet::executeStruggle, &EnemyPamet::exitStruggle);
    mStateMachine.registerState(cState_PreReturn, "cState_PreReturn", &EnemyPamet::enterPreReturn, &EnemyPamet::executePreReturn, &EnemyPamet::exitPreReturn);
    mStateMachine.registerState(cState_Return, "cState_Return", &EnemyPamet::enterReturn, &EnemyPamet::executeReturn, &EnemyPamet::exitReturn);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyPamet::enterReaction, &EnemyPamet::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyPamet::enterDie, &EnemyPamet::executeDie, NULL);
    mStateMachine.change(cState_Walk);
    mEnemyFlags = (mEnemyFlags | 0x8000) & ~0x80000;
    setLaunchAnim(-1, 0);
    setFallAnim(5);
    updateModel(NULL, 0);
}

EnemyPamet::~EnemyPamet()
{

}

bool EnemyDamage::isFire()
{
    s32 element;
    s8 kind = mKind;
    if (kind == 1) {
        element = 1;
    } else {
        if (kind == 3) {
            element = mElement;
            if (element == 1) return element;
        }
        element = 0;
    }
    return element;
}
