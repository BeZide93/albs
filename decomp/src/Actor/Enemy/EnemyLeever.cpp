#include "Actor/Enemy/EnemyLeever.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/SandDiverState.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/AngleTables.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "Types.hpp"

extern u8 data_006978A4[];

void EnemyLeever::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) return;
    playAnim(5, -1, 0);
}

void EnemyLeever::executeAppear()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Move);
    }
    moveTo(Actor::getPlayerPosition());
}

bool EnemyLeever::moveTo(sead::Vector3f* target)
{
    f32 cos;
    f32 sin;
    sead::Vector3f toTarget;
    f32 x;
    s32 targetAngle;
    toTarget.setSub(*target, mPosition);
    toTarget.y = 0.0f;
    toTarget.normalize();
    f32 toTargetZ = toTarget.z;
    f32 toTargetX = toTarget.x;
    if (toTargetZ == 0.0f && toTargetX == 0.0f) {
        targetAngle = 0;
    } else if (!(toTargetZ >= 0.0f)) {
        if (!(toTargetX >= 0.0f)) {
            if (!(toTargetZ <= toTargetX)) {
                targetAngle = (s32)(s32)0xC0000000 - atanTable(toTargetZ / toTargetX);
            } else {
                targetAngle = atanTable(toTargetX / toTargetZ) + (s32)(s32)0x80000000;
            }
        } else if (!(-toTargetZ >= toTargetX)) {
            targetAngle = atanTable(-toTargetZ / toTargetX) + 0x40000000;
        } else {
            targetAngle = (s32)(s32)0x80000000 - atanTable(toTargetX / -toTargetZ);
        }
    } else if (!(toTargetX >= 0.0f)) {
        if (!(toTargetZ >= -toTargetX)) {
            targetAngle = atanTable(toTargetZ / -toTargetX) + (s32)(s32)0xC0000000;
        } else {
            targetAngle = -atanTable(-toTargetX / toTargetZ);
        }
    } else if (!(toTargetZ >= toTargetX)) {
        targetAngle = 0x40000000 - atanTable(toTargetZ / toTargetX);
    } else {
        targetAngle = atanTable(toTargetX / toTargetZ);
    }
    chaseRate(&mMoveAngle, targetAngle, 0, sEnemyLeeverTurnMax, 0.1f);
    sinCos(&sin, &cos, mMoveAngle);
    f32 speed = mSpeed;
    mVelocity.x = speed * sin;
    mVelocity.z = speed * cos;
    return true;
}

void EnemyLeever::calc()
{
    sead::Vector3f effect2;
    s32 effect[2];
    f32 x;
    f32 y;
    xlink::EventELink* event2;
    bool v = updateDamage();
    if (!v) return;
    s8 state = mStateMachine.mState;
    if (state != 6 && state != 7 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    mSandDiver.update();
    s32 isAbove = mSandDiver.mState >= cSandDiverState_Above ? 1 : 0;
    s32 enemyFlags = mEnemyFlags;
    mEnemyFlags = isAbove != 0 ? enemyFlags | 16 : enemyFlags & ~16;
    if ((u8)mStateMachine.mState != cState_Idle) {
        f32 gravity = getGravity();
        f32 fallSpeed = mVelocity.y - gravity;
        f32 fallSpeedMin = -getMaxFallSpeed();
        if (fallSpeed < fallSpeedMin) fallSpeed = fallSpeedMin;
        mVelocity.y = fallSpeed;
        stopFall(&mVelocity.y);
        s8 state2 = mStateMachine.mState;
        if (state2 == 2 || state2 == 3) {
            if (!mAppearEffect.mEvent) {
                xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
                if (!effects) {
                    mAppearEffect.mId = 0;
                    goto L6A;
                }
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Appear");
                mAppearEffect = (*(xlink::HandleELink*)effect);
                if (!mAppearEffect.mEvent) goto L6A;
            }
            y = mPosition.y;
            f32 z = mPosition.z;
            effect2.x = mPosition.x;
            effect2.y = y;
            effect2.z = z;
            effect2.y = y + mSandDiver.mDepth;
            xlink::EventELink* event = mAppearEffect.mEvent;
            if (!event || event->mId != mAppearEffect.mId) goto L6A;
            event->setPosition(&effect2);
            goto L6A;
        }
    }
    event2 = mAppearEffect.mEvent;
    if (event2) {
        if (event2->mId == mAppearEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event2->mEffect.mEmitterSet;
            if (emitterSet && event2->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event2->mFlags = event2->mFlags & ~4 | 8;
        }
        mAppearEffect.mEvent = NULL;
        mAppearEffect.mId = 0;
    }
L6A:;
    move();
    mIsOnSand = false;
    updateCollision();
    mSandDiver.collide(&mVelocity);
    updateModel(NULL, 0);
}

void EnemyLeever::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyLeever::executeHide()
{
    u32 time = mTimer.mTime;
    if (mTimer.mDuration > time) {
        mTimer.mTime = (s32)time + 1;
    } else if (isPlayerInRange(4.0f, 0.0f)) {
        mStateMachine.change(cState_Appear);
    }
}

void EnemyLeever::executeIdle()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Appear);
}

void EnemyLeever::executeMove()
{
    f32 x;
    f32 newSpeed;
    bool isPlayerNear = isPlayerInRange(5.0f, 0.0f);
    if (!isPlayerNear) {
        u32 time = mTargetTimer.mTime;
        if (mTargetTimer.mDuration > time) {
            mTargetTimer.mTime = (s32)time + 1;
        } else {
            s32 duration = (s32)getRandom()->getU32(0x28) + 0x14;
            mTargetTimer.mDuration = duration;
            if (duration == 0) {
                mTargetTimer.mRate = 0.0f;
            } else {
                mTargetTimer.mRate = 1.0f / (f32)(u32)duration;
            }
            mTargetTimer.mTime = 0;
            u32 randomAngle = getRandom()->getU32();
            mTargetPosition = mPosition;
            if (!mIsOnSand) mTargetPosition = mStartPosition;
            f32* table = &sSinCosTable[(randomAngle >> 0x18) * 4];
            f32 distance = getRandom()->getF32() * 1.0f + 2.0f;
            mTargetPosition.x = mTargetPosition.x + (*table + table[1] * ((f32)(u32)(randomAngle & 0xFFFFFF) * 5.9604645e-8f)) * distance;
            mTargetPosition.z = mTargetPosition.z + (table[2] + table[3] * ((f32)(u32)(randomAngle & 0xFFFFFF) * 5.9604645e-8f)) * distance;
        }
    } else {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 playerY = playerPosition->y;
        f32 playerX = playerPosition->x;
        mTargetPosition.z = playerPosition->z;
        mTargetPosition.y = playerY;
        mTargetPosition.x = playerX;
    }
    s32 framesLeft = mTimer.mDuration - mTimer.mTime;
    if (framesLeft <= 0x1E) {
        f32 speed = mSpeed;
        newSpeed = speed + (0.0f - speed) * (1.0f / (f32)(framesLeft > 1 ? framesLeft : 1));
    } else {
        f32 speed2 = mSpeed;
        newSpeed = speed2 + (0.03f - speed2) * 0.05f;
    }
    mSpeed = newSpeed;
    moveTo(&mTargetPosition);
    applyGravity(&mVelocity.y, true, getGravity());
    u32 time2 = mTimer.mTime;
    if (mTimer.mDuration <= time2) {
        if (mIsOnSand) {
            mStateMachine.change(cState_Disappear);
            return;
        }
    } else {
        mTimer.mTime = (s32)time2 + 1;
        if (mIsOnSand) return;
    }
    if (framesLeft < 0x1E) {
        mTimer.mDuration = 0x28;
        mTimer.mRate = 0.025f;
        mTimer.mTime = 0;
    }
}

EnemyLeever::EnemyLeever(ActorParam* param)
    : EnemyBase(param, &sEnemyLeeverParam), mSandDiver(this, &mPosition, false, 1.25f, 0.5f)
{
    mStateMachine.mOwner = NULL;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mTargetTimer.mTime = 0;
    mTargetTimer.mDuration = 0;
    mTargetTimer.mRate = 1.0f;
    mSpeed = 0.0f;
    mMoveAngle = param->mAngleY;
    mTargetPosition = *&sead::Vector3f::zero;
    mAppearEffect.mEvent = NULL;
    mSandPillarId = 0;
    copy<2>((void*)mCollideDelegate.mFunction, (void*)data_006978A4);
    mCollideDelegate.mOwner = this;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    createAnim(6);
    for (s32 i = 0; i < 6; i++) {
        addAnim(i, sEnemyLeeverAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 8;
    mStateMachine.initialize(this, 8);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &EnemyLeever::enterIdle, &EnemyLeever::executeIdle, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyLeever::enterHide, &EnemyLeever::executeHide, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyLeever::enterAppear, &EnemyLeever::executeAppear, NULL);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &EnemyLeever::enterDisappear, &EnemyLeever::executeDisappear, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyLeever::enterMove, &EnemyLeever::executeMove, NULL);
    mStateMachine.registerState(cState_SandUpStop, "cState_SandUpStop", &EnemyLeever::enterSandUpStop, &EnemyLeever::executeSandUpStop, &EnemyLeever::exitSandUpStop);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyLeever::enterReaction, &EnemyLeever::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyLeever::enterDie, &EnemyLeever::executeDie, NULL);
    if (mFlagNums[0] == 0) {
        mStateMachine.change(cState_Hide);
    } else if (isFlagOn(0)) {
        mIsDead = true;
    } else {
        mStateMachine.change(cState_Idle);
    }
    mEnemyFlags |= 0x8000;
    setKnockBackTurn(-1, 0x7FFF);
    setDieTurn(-1, 0x7FFF, false);
    setLaunchAnim(3, -1);
    mStunAnim = 2;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setSandPillarAnims(3, -1);
    setFallAnim(3);
}

EnemyLeever::~EnemyLeever()
{

}
