#include "Actor/Enemy/EnemyTainonBaseParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyTainonBase.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "Types.hpp"

extern s32 data_0069AAF4;
extern s32 data_0069AAF8;
extern s32 data_0069AAFC;
extern s32 data_0069AB00;

void EnemyTainonBase::updateMove()
{
    f32 y;
    f32 gravity = getGravity();
    f32 fallSpeed = mVelocity.y - gravity;
    f32 maxFallSpeed = -getMaxFallSpeed();
    if (fallSpeed < maxFallSpeed) fallSpeed = maxFallSpeed;
    mVelocity.y = fallSpeed;
    f32 targetSpeed = 0.0f;
    if (!chaseRate(&mMoveAngle, mTargetAngle, 0, sEnemyTainonTurnStep, 1.0f)) {
        mSpeed = targetSpeed;
    } else {
        updateTargetAngle();
        s32 isForward = 0;
        s32 quarterAngle = mMoveAngle + 0x20000000;
        y = mVelocity.y;
        s32 isSideways = isForward;
        if (2 != (s32)((u32)quarterAngle >> 0x1E)) {
            if ((s32)((u32)quarterAngle >> 0x1E) == 0) {
                if (mMoveDirection != 2) goto L52;
            } else if (3 != (s32)((u32)quarterAngle >> 0x1E)) {
                if (1 != (s32)((u32)quarterAngle >> 0x1E)) goto L3C;
                if (mMoveDirection == 3) goto L52;
            } else if (mMoveDirection == 1) {
                goto L52;
            }
        } else if (mMoveDirection != 0) {
            goto L52;
        }
        isSideways = 1;
        goto L3C;
    L52:;
        isForward = 1;
    L3C:;
        mMoveDirection = (u32)quarterAngle >> 0x1E;
        if (isForward != 0) {
            targetSpeed = 0.05f;
            if (getAnim() != 2) changeAnim(2, -1, 0);
        }
        if (isSideways != 0) {
            targetSpeed = 0.02f;
            if (mMoveDirection != 1 || getAnim() == 3) {
                if (mMoveDirection == 3 && getAnim() != 4) playAnim(4, -1, 0);
            } else {
                playAnim(3, -1, 0);
            }
        }
        f32 speed = mSpeed;
        f32 newSpeed = speed + (targetSpeed - speed) * 0.25f;
        mSpeed = newSpeed;
        setVelocity(mMoveAngle, newSpeed);
        mVelocity.y = y;
    }
}

void EnemyTainonBase::enterStop()
{
    changeAnim(0, -1, 0);
}

void EnemyTainonBase::executeReaction()
{
    f32 targetScale;
    f32 reactionScale;
    if (mLife <= 0) {
        s32 anim = getAnim();
        if (anim != 5) {
            targetScale = 0.001f;
        } else {
            u32 time = mTimer.mTime;
            if (time < mTimer.mDuration) {
                mTimer.mTime = (s32)time + 1;
                goto L13;
            }
            targetScale = 0.0f;
        }
        reactionScale = mReactionScale;
        mReactionScale = reactionScale + (targetScale - reactionScale) * 0.05f;
    L13:;
        f32 reactionScale2 = mReactionScale;
        mModelScale.x = reactionScale2;
        mModelScale.y = reactionScale2;
        mModelScale.z = reactionScale2;
    }
    if ((u8)mReaction->mStateMachine.mState == cState_Stop || mReactionScale <= 0.01f) mStateMachine.change(mLife <= 0 ? 4 : 2);
}

void EnemyTainonBase::enterAwake()
{
    changeAnim(1, -1, 0);
    mEnemyFlags |= 0x84;
    mParts.enableAttacks(1);
    mTimer.mDuration = 0xA;
    mTimer.mRate = 0.1f;
    mTimer.mTime = 0;
    mEnemyFlags |= 2;
    mParts.showShadows(true);
}

f32 EnemyTainonBase::getDamageRate(HitInfo* hit)
{
    HitKind kind = hit->mKind;
    return kind == cHitKind_Ice || (kind != cHitKind_Bomber && (u8)mStateMachine.mState == cState_Stop) ? 0.0f : 1.0f;
}

void EnemyTainonBase::enterReaction()
{
    mTimer.mDuration = 0xA;
    mTimer.mRate = 0.1f;
    mTimer.mTime = 0;
    mReactionScale = mModelScale.x;
}

EnemyReactionKind EnemyTainonBase::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind result = reaction;
    if (reaction != cRT_DrinkPurple) {
        s8 kind = damage->mKind;
        if (kind == 0xB) {
            result = cRT_KnockBack;
            return result;
        }
        if (kind != 3) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (kind == 5) {
                sPlayerMgr2->startSwordRecoil(&mPosition, false, 0.3f);
            } else if (kind == 8) {
                sPlayerMgr2->startHammerRecoil(&mPosition, 0.3f);
                startInvalidEffect(mHit);
                playReflectSound(damage->mKind, 0);
                setInvincible(damage->mKind, (s8)damage->mElement);
            } else if (kind == 0xE) {
                sPlayerMgr2->startNetRecoil(&mPosition, 0.3f);
                startInvalidEffect(mHit);
                playReflectSound(damage->mKind, 0);
                setInvincible(damage->mKind, (s8)damage->mElement);
            } else {
                if (kind == 1 || kind == 3 || kind == 0xD) goto L21;
                playReflectSound(kind, 0);
            }
            return (EnemyReactionKind)33;
        }
        if (damage->mElement == 2) {
            result = cRT_BigKnockBack;
            return result;
        }
    L21:;
        mHasDeathEffect = false;
    }
    mStatus |= 128;
    return result;
}

void EnemyTainonBase::enterMove()
{
    enableAttack();
    mBodyMask |= 0x800;
    CollisionShape* attackShape = mAttackShape;
    if (attackShape) attackShape->mFlags |= 8;
    updateTargetAngle();
}

void EnemyTainonBase::updateTargetAngle()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    f32 x;
    if (mTurnDelay == 0) {
        vector = *&sead::Vector3f::zero;
        toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
        s32 direction = (u32)(angleOf(toPlayer) + 0x20000000) >> 0x1E;
        s16 firstAxis = mFirstAxis;
        if (firstAxis == 1) {
            if (direction == 3 || direction == 1) {
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                f32 distanceZ = mPosition.z - playerPosition->z;
                if (!(distanceZ > 0.0f)) distanceZ = -distanceZ;
                if (distanceZ > 1.0f) {
                    sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
                    direction = playerPosition2->z < mPosition.z ? 2 : 0;
                }
            }
        } else if (firstAxis == 2 && (direction == 0 || direction == 2)) {
            sead::Vector3f* playerPosition3 = Actor::getPlayerPosition();
            f32 distanceX = mPosition.x - playerPosition3->x;
            if (!(distanceX > 0.0f)) distanceX = -distanceX;
            if (distanceX > 1.0f) {
                sead::Vector3f* playerPosition4 = Actor::getPlayerPosition();
                direction = playerPosition4->x < mPosition.x ? 3 : 1;
            }
        }
        mTargetAngle = direction << 0x1E;
    }
}

void EnemyTainonBase::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 0 && state != 1 && state != 3 && state != 4 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    if ((u8)mStateMachine.mState == cState_Move) {
        applyGravity(&mVelocity.y, true, getGravity());
        stopFall(&mVelocity.y);
    }
    s8 state2 = mStateMachine.mState;
    if (state2 == 0 || state2 == 1) setLife(getLifeMax());
    move();
    updateCollision();
    u16 turnDelay = mTurnDelay;
    if (turnDelay != 0) mTurnDelay = turnDelay - 1;
    updateModel(NULL, 0);
}

void EnemyTainonBase::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyTainonBase::onCollide(ContactInfo* contact)
{
    sead::Vector3f toPlayer;
    s32 b2c;
    s32 b28;
    s32 b24[2];
    f32 y = contact->mNormal.y;
    s32 state = (u8)mStateMachine.mState;
    if (!(y > 0.0f)) y = -y;
    f32 x = y;
    if (state == 2 && x < 0.4f) {
        s32 wallAngle = angleOf(contact->mNormal);
        b2c = mTargetAngle - wallAngle + (s32)(s32)0x80000000;
        s32 angleToWall = absAngle(&b2c);
        if (angleToWall < 0x60000000) {
            toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
            s32 newAngle = angleOf(toPlayer);
            s32 wallDirection = (u32)(angleToWall + 0x20000000) >> 0x1E;
            s32 playerAngle = newAngle;
            if (wallDirection == (s32)((u32)(newAngle + 0x20000000) >> 0x1E)) {
                b28 = playerAngle - ((wallDirection << 0x1E) + 0x40000000);
                s32 angleToLeft = absAngle(&b28);
                field<s32>(b24, 0x0) = playerAngle - ((wallDirection << 0x1E) + (s32)(s32)0xC0000000);
                if ((u32)angleToLeft < (u32)absAngle((s32*)b24)) {
                    newAngle = (wallDirection << 0x1E) + 0x40000000;
                } else {
                    newAngle = (wallDirection << 0x1E) + (s32)(s32)0xC0000000;
                }
            }
            mTargetAngle = newAngle;
        }
    }
    EnemyBase::onCollide(contact);
}

void EnemyTainonBase::executeMove()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        if ((s32)((s32)time + 1) != 0) {
            mEnemyFlags |= 0x30;
            setMoveKind(0);
        }
    }
    u32 time2 = mTimer.mTime;
    f32 shadowScale = (f32)(u32)time2 * 0.1f;
    if (time2 >= mTimer.mDuration || shadowScale > 1.0f) shadowScale = 1.0f;
    mShadowScale = shadowScale;
    updateMove();
}

void EnemyTainonBase::executeStop()
{
    sead::Vector3f toPlayer;
    s32 b14[2];
    if (!mWaitsForFlag || isFlagOn(0)) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 heightDistance = playerPosition->y - mPosition.y;
        if (!(heightDistance > 0.0f)) heightDistance = -heightDistance;
        if (heightDistance <= 0.1f && getPlayerDistanceSq() < 25.0f) {
            toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
            s32 playerAngle = angleOf(toPlayer);
            field<s32>(b14, 0x0) = mAngle - playerAngle;
            s32 angleDistance = absAngle((s32*)b14);
            if ((u32)angleDistance <= (u32)sEnemyTainonWakeAngle) mStateMachine.change(cState_Awake);
        }
    }
}

EnemyTainonBase::EnemyTainonBase(ActorParam* param)
    : EnemyBase(param, &sEnemyTainonParam)
{
    mStateMachine.mOwner = NULL;
    s32 v = data_0069AAF4;
    mOwnContactDelegate.mFunction[1] = data_0069AAF8;
    mOwnContactDelegate.mOwner = this;
    mOwnContactDelegate.mFunction[0] = v;
    mSpeed = 0.0f;
    mReactionScale = 0.0f;
    mTargetAngle = 0;
    mMoveAngle = 0;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mMoveDirection = -1;
    s32 flagNums = param->mFlagNums[0];
    if (flagNums != 0) flagNums = 1;
    mWaitsForFlag = flagNums;
    mTurnDelay = 0;
    f32 axisArg = (f32)param->mArgs[1];
    if (axisArg < 0.0f) {
        axisArg = 0.0f;
    } else if (axisArg > 2.0f) {
        axisArg = 2.0f;
    }
    mFirstAxis = toInt(axisArg);
    createAnim(7);
    for (s32 i = 0; i < 7; i++) {
        addAnim(i, sEnemyTainonAnimNames[i]);
    }
    startAnim();
    mPitch = sEnemyTainonPitch;
    updateModel(NULL, 0);
    s32 v10 = data_0069AAFC;
    s32 v11 = data_0069AB00;
    mOwnContactDelegate.mOwner = this;
    mOwnContactDelegate.mFunction[0] = v10;
    mOwnContactDelegate.mFunction[1] = v11;
    mContactDelegate = (ContactDelegate*)&mOwnContactDelegate;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &EnemyTainonBase::enterStop, &EnemyTainonBase::executeStop, NULL);
    mStateMachine.registerState(cState_Awake, "cState_Awake", &EnemyTainonBase::enterAwake, &EnemyTainonBase::executeAwake, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyTainonBase::enterMove, &EnemyTainonBase::executeMove, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyTainonBase::enterReaction, &EnemyTainonBase::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyTainonBase::enterDie, &EnemyTainonBase::executeDie, NULL);
    mEnemyFlags |= 0x60800;
    setDieKnockBack(6, -1, -1, -1.0f, -1.0f, -1, false, 0x7FFF);
    mEnemyFlags &= ~0x30;
    setMoveKind(2);
    mEnemyFlags &= ~0x84;
    mParts.enableAttacks(0);
    disableAttack();
    mBodyShape->mAttribute = 0xE0;
    mEnemyFlags &= ~2;
    mParts.showShadows(false);
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags |= 0x100000;
    mStateMachine.change(cState_Stop);
}
