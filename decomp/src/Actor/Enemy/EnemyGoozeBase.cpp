#include "Actor/Enemy/EnemyGoozeBase.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyGoozeType.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/AngleTables.hpp"
#include "Math/DirectionVector.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/RandomSelector.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void func_00323DEC();

void EnemyGoozeBase::calc()
{
    bool isPlayerScaled = sPlayerMgr->isPlayerScaled();
    f32 modelHeight = mModelHeight;
    if (!isPlayerScaled) {
        f32 raisedHeight = modelHeight + (0.22f - modelHeight) * 0.05f;
        mModelHeight = raisedHeight;
        mModelOffset.y = raisedHeight;
    } else {
        f32 loweredHeight = modelHeight + -modelHeight * 0.05f;
        mModelHeight = loweredHeight;
        mModelOffset.y = loweredHeight;
    }
    if (!updateDamage()) return;
    if ((u8)mStateMachine.mState != cState_Reaction) {
        GuardContact* guardContact = mGuardContact;
        if (guardContact->mActorId != 0) {
            s32 playerId = sPlayerMgr->getPlayerId();
            if (guardContact->mActorId != playerId) mHasHitActor = true;
        }
        if (checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    }
    mStateMachine.execute();
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) mTimer.mTime = (s32)time + 1;
    if (!touchesValley()) {
        if (!isOnGround()) {
            if ((u8)mStateMachine.mState != cState_Reaction) {
                f32 gravity = getGravity();
                f32 velocityY = mVelocity.y - gravity;
                if (velocityY < -0.2f) velocityY = -0.2f;
                mVelocity.y = velocityY;
            }
        } else {
            mVelocity.y = getGroundVelocityY();
        }
    }
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyGoozeBase::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyGoozeBase::executeWait()
{
    if (mTimer.mTime < mTimer.mDuration) return;
    mStateMachine.change(cState_Walk);
}

void EnemyGoozeBase::executeWalk()
{
    sead::Vector3f move3;
    sead::Vector3f newVelocity3;
    sead::Vector3f move2;
    sead::Vector3f newVelocity2;
    sead::Vector3f product2;
    sead::Vector3f move;
    s32 newVelocity;
    sead::Vector3f product;
    f32 x;
    s32 moveAngle;
    mVelocity.setMul(mVelocity, 0.997f);
    if (!mBlockedDirections.update(&mPosition, &mVelocity)) {
        if (!mHasHitActor) {
            mBlockedDirections.getLastMove(&move);
            f32 moveZ = move.z;
            f32 moveX = move.x;
            if (moveZ == 0.0f && moveX == 0.0f) {
                moveAngle = 0;
            } else if (!(moveZ >= 0.0f)) {
                if (!(moveX >= 0.0f)) {
                    if (!(moveZ <= moveX)) {
                        moveAngle = (s32)(s32)0xC0000000 - atanTable(moveZ / moveX);
                    } else {
                        moveAngle = atanTable(moveX / moveZ) + (s32)(s32)0x80000000;
                    }
                } else if (!(-moveZ >= moveX)) {
                    moveAngle = atanTable(-moveZ / moveX) + 0x40000000;
                } else {
                    moveAngle = (s32)(s32)0x80000000 - atanTable(moveX / -moveZ);
                }
            } else if (!(moveX >= 0.0f)) {
                if (!(moveZ >= -moveX)) {
                    moveAngle = atanTable(moveZ / -moveX) + (s32)(s32)0xC0000000;
                } else {
                    moveAngle = -atanTable(-moveX / moveZ);
                }
            } else if (!(moveZ >= moveX)) {
                moveAngle = 0x40000000 - atanTable(moveZ / moveX);
            } else {
                moveAngle = atanTable(moveX / moveZ);
            }
            s32 newAngle = moveAngle;
            newVelocity = newAngle - mAngle;
            if ((u32)absAngle(&newVelocity) >= 0x55555555) {
                mAngle = newAngle;
            } else {
                approach(&mAngle, newAngle, 0.3f);
            }
        } else {
            mDirectionSelector->clear();
            for (s32 i = 0; i < 4; i++) {
                if (mDirection != i || mBlockedDirections.isBlocked4((s8)i, NULL)) mDirectionSelector->add(i, 1.0f);
            }
            s32 freeDirection = (s8)mDirectionSelector->select(getRandom());
            mDirection = freeDirection;
            f32 velocityX = mVelocity.x;
            f32 velocityZ = mVelocity.z;
            move2.x = 0.0f;
            move2.y = 0.0f;
            move2.z = 0.0f;
            getDirectionVector4(freeDirection, &move2);
            product.setMul(move2, __builtin_sqrtf(velocityX * velocityX + velocityZ * velocityZ));
            newVelocity2 = product;
            copyXZ(&mVelocity, &newVelocity2);
            mHasHitActor = false;
        }
    } else {
        sead::Random* random = getRandom();
        s32 turnedDirection = mBlockedDirections.chooseDirection4(mDirection, random);
        mDirection = turnedDirection;
        f32 velocityX2 = mVelocity.x;
        f32 velocityZ2 = mVelocity.z;
        move3.x = 0.0f;
        move3.y = 0.0f;
        move3.z = 0.0f;
        getDirectionVector4(turnedDirection, &move3);
        product2.setMul(move3, __builtin_sqrtf(velocityX2 * velocityX2 + velocityZ2 * velocityZ2));
        newVelocity3 = product2;
        copyXZ(&mVelocity, &newVelocity3);
        mHasHitActor = false;
    }
    if (mTimer.mTime < mTimer.mDuration) {
        playSE2(sead::SafeString("SE_Gooze_V_MOVE"), NULL);
        return;
    }
    mStateMachine.change(cState_Wait);
}

EnemyGoozeBase::EnemyGoozeBase(ActorParam* param)
    : EnemyGoozeType(param, &sEnemyGoozeParam)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    mDirection = 0;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    __aeabi_vec_ctor_nocookie_nodtor(&mBlockedDirections, (void*)&func_00323DEC, 16, 8);
    mBlockedDirections.mPositions = NULL;
    mBlockedDirections.mPositionNumMax = 0;
    mBlockedDirections.mFirstPosition = 0;
    mBlockedDirections.mPositionNum = 0;
    if (mBlockedDirections.mPositionBuffer) {
        mBlockedDirections.mPositions = &mBlockedDirections.mPositionBuffer[0];
        mBlockedDirections.mPositionNumMax = 0xA;
    }
    mBlockedDirections.mRadius = 0.0f;
    mBlockedDirections.mSpeed = 0.0f;
    mHasHitActor = false;
    mDirectionSelector = NULL;
    mModelHeight = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    createAnim(9);
    for (s32 i = 0; i < 9; i++) {
        addAnim(i, sEnemyGoozeAnimNames[i]);
    }
    startAnim();
    playAnim(1, -1, 0);
    setAnimSpeed(1.0f);
    Animator* anim = mAnim;
    u32 randomFrame = sGlobalRandom->getU32(toUInt(anim->mTracks->mEndFrame));
    AnimTrack* tracks = anim->mTracks;
    f32 startFrame = (f32)(u32)randomFrame;
    if (tracks->mFrame != startFrame) {
        tracks->mFrame = startFrame;
        tracks->mIsFrameSet = true;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyGoozeBase::enterWalk, &EnemyGoozeBase::executeWalk, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyGoozeBase::enterWait, &EnemyGoozeBase::executeWait, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyGoozeBase::enterReaction, &EnemyGoozeBase::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyGoozeBase::enterDie, &EnemyGoozeBase::executeDie, NULL);
    mStateMachine.change(cState_Walk);
    mBlockedDirections.initialize(mCollisionRadius, 0.08f);
    mDirectionSelector = new RandomSelector(4);
    setLaunchAnim(3, -1);
    mStunAnim = 4;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setKnockBackAnim(2, -1, 0x7FFF);
    setDieKnockBack(6, 7, -1, 0.265f, 0.02f, 0x16, false, 0x7FFF);
    setFallAnim(3);
    setSandPillarAnims(8, 0);
}
