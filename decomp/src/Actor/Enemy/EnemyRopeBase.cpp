#include "Actor/Enemy/EnemyRopeBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyRopeType.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/RandomSelector.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void EnemyRopeBase::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u32)((u8)reaction - 0x15) > 7) return;
    playAnim(6, -1, 0);
}

void EnemyRopeBase::calc()
{
    sead::Matrix33f rotation;
    if (updateDamage()) {
        if ((u8)mStateMachine.mState != cState_Reaction) {
            GuardContact* guardContact = mGuardContact;
            if (guardContact->mActorId != 0) {
                s32 playerId = sPlayerMgr->getPlayerId();
                if (guardContact->mActorId != playerId) mHasHitActor = true;
            }
            if (checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        }
        mStateMachine.execute();
        if (!touchesValley()) {
            if (!isOnGround()) {
                s8 state = mStateMachine.mState;
                if (state != 6 && state != 4) {
                    if (mAirFrames > 0xA && state != 0 && state != 7) mStateMachine.change(cState_Fall);
                    mAirFrames++;
                    f32 gravity = getGravity();
                    f32 speedY = mVelocity.y - gravity;
                    if (speedY < -0.2f) speedY = -0.2f;
                    mVelocity.y = speedY;
                }
            } else {
                mAirFrames = 0;
                mVelocity.y = getGroundVelocityY();
            }
        }
        move();
        updateCollision();
        updateModel(NULL, 0);
        makeRotationXYZ(&rotation, 0, mAngle, 0);
        mShadow->setRotation(&rotation);
    }
}

void EnemyRopeBase::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyRopeBase::executeFall()
{
    s32 nextState;
    if (isOnGround()) {
        if (getAnim() == 3) {
            nextState = 1;
        } else {
            nextState = 3;
        }
        mStateMachine.change(nextState);
    }
}

void EnemyRopeBase::executeWait()
{
    s32 b1040;
    sead::Vector3f vector;
    sead::Vector3f toPlayer;
    s32 direction;
    s32 anim;
    u32 time = mTimer.mTime;
    u32 duration = mTimer.mDuration;
    if (time < duration) mTimer.mTime = (s32)time + 1;
    if (mTimer.mTime >= duration) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 offsetX = playerPosition->x - mPosition.x;
        f32 offsetZ = playerPosition->z - mPosition.z;
        if (sPlayerMgr->isPlayerScaled() || offsetX * offsetX + offsetZ * offsetZ > 16.0f) {
            direction = (s8)getRandom()->getU32(4);
        } else {
            toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
            vector = toPlayer;
            direction = getDirection(&vector);
        }
        mDirection = direction;
        mTimer.mDuration = 0x64;
        mTimer.mRate = 0.01f;
        mTimer.mTime = 0;
        mTargetAngle = (u8)mDirection << 0x1E;
        mStartAngle = mAngle;
        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
        f32 newOffsetX = playerPosition2->x - mPosition.x;
        f32 newOffsetZ = playerPosition2->z - mPosition.z;
        if (sPlayerMgr->isPlayerScaled() || newOffsetX * newOffsetX + newOffsetZ * newOffsetZ > 16.0f) {
            mIsRunning = false;
            anim = 1;
            mWalkAnim = 1;
        } else {
            anim = 2;
            mIsRunning = true;
            mWalkAnim = anim;
        }
        playAnim(anim, -1, 0);
        setAnimSpeed(1.0f);
        s32 targetAngle = mTargetAngle;
        if (!mIsRunning) {
            makeVector(&mVelocity, targetAngle, 0.04f);
        } else {
            makeVector(&mVelocity, targetAngle, 0.075f);
        }
        b1040 = mTargetAngle - mStartAngle;
        if ((u32)absAngle(&b1040) <= 0x1C71C71C) {
            mStateMachine.change(cState_Walk);
            return;
        }
        mStateMachine.change(cState_RotateWait);
    }
}

void EnemyRopeBase::executeWalk()
{
    sead::Vector3f moved;
    s32 angleDiff[2];
    f32 x = mVelocity.z * 0.997f;
    mVelocity.x *= 0.997f;
    mVelocity.z = x;
    bool blocked = mBlockedDirections.update(&mPosition, &mVelocity);
    if ((s32)mStateMachine.mTimer > 1) {
        if (!blocked) {
            if (!mHasHitActor) {
                mBlockedDirections.getLastMove(&moved);
                s32 moveAngle = angleOf(moved);
                if (moved.x != 0.0f || moved.z != 0.0f) {
                    angleOf(mVelocity);
                    field<s32>(angleDiff, 0x0) = mTargetAngle - moveAngle;
                    if ((u32)absAngle((s32*)angleDiff) > 0x1C71C71C) {
                        mStartAngle = mAngle;
                        mTargetAngle = moveAngle;
                        goto L51;
                    }
                }
                approach(&mAngle, moveAngle, 0.3f);
                mTargetAngle = mAngle;
                goto L7A;
            }
            mDirectionSelector->clear();
            for (s32 i = 0; i < 4; i++) {
                if (mDirection != i || mBlockedDirections.isBlocked4((s8)i, NULL)) mDirectionSelector->add(i, 1.0f);
            }
            s32 newDirection = (s8)mDirectionSelector->select(getRandom());
            mDirection = newDirection;
            mHasHitActor = false;
            mTargetAngle = newDirection << 0x1E;
            s32 angle = mAngle;
            mStartAngle = angle;
            if (newDirection == (s32)((u32)(angle + 0x20000000) >> 0x1E)) goto L7A;
        } else {
            sead::Random* random = getRandom();
            s32 freeDirection = mBlockedDirections.chooseDirection4(mDirection, random);
            mDirection = freeDirection;
            mHasHitActor = false;
            mTargetAngle = freeDirection << 0x1E;
            s32 angle2 = mAngle;
            mStartAngle = angle2;
            if (freeDirection == (s32)((u32)(angle2 + 0x20000000) >> 0x1E)) goto L7A;
        }
    L51:;
        mStateMachine.change(cState_RotateWait);
        return;
    L7A:;
        u32 time = mTimer.mTime;
        u32 duration = mTimer.mDuration;
        if (time < duration) {
            time = (s32)time + 1;
            mTimer.mTime = time;
        }
        if (time >= duration) mStateMachine.change(cState_Wait);
    }
}

EnemyRopeBase::EnemyRopeBase(ActorParam* param)
    : EnemyRopeType(param, &sEnemyRopeParam),
      mDirection(0),
      mHasHitActor(false),
      mDirectionSelector(NULL),
      mAirFrames(0),
      mStartAngle(0),
      mTargetAngle(0),
      mEaseOutAngle(NULL),
      mWalkVelocity(sead::Vector3f::zero),
      mWalkAnim(0),
      mTurnSpeed(0.0f),
      mIsRunning(false)
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEaseOutAngle = new EaseOutAngle(0.1f);

    createAnim(8);
    for (s32 i = 0; i < 8; i++) addAnim(i, sEnemyRopeAnimNames[i]);
    startAnim();
    playAnim(3, -1, false);
    setAnimSpeed(1.0f);
    f32 frame = sGlobalRandom->getU32((u32)mAnim->mTracks->mEndFrame);
    AnimTrack* track = mAnim->mTracks;
    if (track->mFrame != frame) {
        track->mFrame = frame;
        track->mIsFrameSet = true;
    }

    mStateMachine.initialize(this, 8);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 8;
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyRopeBase::enterFall, &EnemyRopeBase::executeFall, NULL);
    mStateMachine.registerState(cState_FallAnimWait, "cState_FallAnimWait", &EnemyRopeBase::enterFallAnimWait, &EnemyRopeBase::executeFallAnimWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyRopeBase::enterWalk, &EnemyRopeBase::executeWalk, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyRopeBase::enterWait, &EnemyRopeBase::executeWait, NULL);
    mStateMachine.registerState(cState_SwitchWait, "cState_SwitchWait", &EnemyRopeBase::enterSwitchWait, &EnemyRopeBase::executeSwitchWait, NULL);
    mStateMachine.registerState(cState_RotateWait, "cState_RotateWait", &EnemyRopeBase::enterRotateWait, &EnemyRopeBase::executeRotateWait, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyRopeBase::enterReaction, &EnemyRopeBase::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyRopeBase::enterDie, &EnemyRopeBase::executeDie, NULL);

    mBlockedDirections.initialize(1.1f, 0.04f);
    mDirectionSelector = new RandomSelector(4);
    if (param->mFlagNums[0] != 0 && !isFlagOn(0)) {
        mStateMachine.change(cState_SwitchWait);
    } else {
        f32 height = mPosition.y - sMapMgr->getGroundHeightAt(&mPosition, -1);
        mStateMachine.change(height < getGravity() ? cState_Wait : cState_Fall);
    }

    setLaunchAnim(6, -1);
    mStunAnim = 5;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setKnockBackAnim(4, -1, 0x7FFF);
    setDieKnockBack(7, -1, -1, 0.3f, 0.0f, 12, false, 0x7FFF);
    setSandPillarAnims(6, 6);
    mEnemyFlags |= 0x8000;
}

// The one of the four directions the vector points to most.
s32 getDirection(sead::Vector3f* vector)
{
    return (u32)(angleOf(*vector) + 0x20000000) >> 0x1E;
}
