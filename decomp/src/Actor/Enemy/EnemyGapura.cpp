#include "Actor/Enemy/EnemyGapura.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Angle.hpp"
#include "Math/DirectionVector.hpp"
#include "Math/RandomSelector.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "Types.hpp"

EnemyReactionKind EnemyGapura::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction == cRT_AttackBack) {
        s8 state = mStateMachine.mState;
        if (state == 4 || state == 5 || state == 6) return cRT_None;
    }
    if (mLife <= 0 && ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3)) setDieKnockBack(16, 0x11, -1, 0.35f, 0.02f, 0x11, false, 0x7FFF);
    return reaction;
}

void EnemyGapura::calc()
{
    bool isPlayerScaled = sPlayerMgr->isPlayerScaled();
    f32 modelHeight = mModelHeight;
    if (!isPlayerScaled) {
        f32 grownHeight = modelHeight + (0.28f - modelHeight) * 0.05f;
        mModelHeight = grownHeight;
        mModelOffset.y = grownHeight;
    } else {
        f32 shrunkHeight = modelHeight + -modelHeight * 0.05f;
        mModelHeight = shrunkHeight;
        mModelOffset.y = shrunkHeight;
    }
    u32 time = mAttackWaitTimer.mTime;
    if (time < mAttackWaitTimer.mDuration) mAttackWaitTimer.mTime = (s32)time + 1;
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 9 && state != 0xA) {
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
                if ((u8)mStateMachine.mState != cState_Reaction) {
                    f32 gravity = getGravity();
                    f32 fallSpeed = mVelocity.y - gravity;
                    if (fallSpeed < -0.2f) fallSpeed = -0.2f;
                    mVelocity.y = fallSpeed;
                }
            } else {
                mVelocity.y = getGroundVelocityY();
            }
        }
        move();
        updateCollision();
        updateModel(NULL, 0);
        mLastPosition = mPosition;
    }
}

void EnemyGapura::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyGapura::executeWait()
{
    sead::Vector3f toTarget2;
    sead::Vector3f toTarget;
    sead::Vector3f directionVector;
    s32 blockedNum;
    sead::Vector3f toPlayer;
    f32 x;
    toTarget.setSub(*sPlayerMgr->mPlayerPosition, mPosition);
    if (canAttackPlayer()) {
        mTargetAngle = angleOf(toTarget);
        mNextState = 4;
        mStateMachine.change(cState_RotateSt);
        return;
    }
    if (mTimer.mTime >= mTimer.mDuration) {
        mDirection = (s32)(getRandom()->getU32(4) << 1) + 1;
        toTarget2.setSub(mHomePosition, mPosition);
        mIsApproachingPlayer = false;
        toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mPosition);
        f32 homeX = toTarget2.x;
        f32 homeZ = toTarget2.z;
        if (homeX * homeX + homeZ * homeZ <= 64.0f) {
            f32 playerX = toPlayer.x;
            f32 playerZ = toPlayer.z;
            if (playerX * playerX + playerZ * playerZ < 36.0f) {
                s32 playerDirection = (u32)(degToAngle(22.5f) + angleOf(toPlayer)) >> 0x1D;
                if (playerDirection != -1 && (playerDirection & (s32)0x80000001) == 1 && getRandom()->getU32(0x64) < 0x32) {
                    mDirection = playerDirection;
                    mIsApproachingPlayer = true;
                }
            }
        } else {
            s32 homeDirection = 1;
            f32 bestDot = -2000.0f;
            for (s32 i = 0; i < 4; i++) {
                blockedNum = 0;
                s32 candidate = (s8)((i << 1) + 1);
                mBlockedDirections.isBlocked(candidate, &blockedNum);
                if (blockedNum == 0) {
                    getDirectionVector(candidate, &directionVector);
                    f32 dot = directionVector.x * toTarget2.x + directionVector.z * toTarget2.z;
                    if (dot > bestDot) {
                        bestDot = dot;
                        homeDirection = candidate;
                    }
                }
            }
            mDirection = homeDirection;
        }
        s8 direction = mDirection;
        if ((s32)((u32)(degToAngle(22.5f) + mAngle) >> 0x1D) != direction) {
            mTargetAngle = direction << 0x1D;
            mNextState = 0;
            mStateMachine.change(cState_RotateSt);
            return;
        }
        mStateMachine.change(cState_WalkSt);
    }
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) mTimer.mTime = (s32)time + 1;
}

EnemyGapura::EnemyGapura(ActorParam* param)
    : EnemyBase(param, &sEnemyGapuraParam),
      mDirection(1),
      mHasHitActor(false),
      mDirectionSelector(NULL),
      mLastPosition(sead::Vector3f::zero),
      mHomePosition(mPosition),
      mTargetAngle(0),
      mEaseOutAngle(NULL),
      mIsApproachingPlayer(false),
      mTurnsRight(false),
      mIsFirstWait(true),
      mAttackSpeed(0.0f),
      mModelHeight(0.0f)
{
    mVelocity.x = mVelocity.y = mVelocity.z = 0.0f;

    createAnim(19);
    for (s32 i = 0; i < 19; i++) addAnim(i, sEnemyGapuraAnimNames[i]);
    startAnim();
    playAnim(0, -1, 0);
    setAnimSpeed(1.0f);
    f32 frame = sGlobalRandom->getU32((u32)mAnim->mTracks->mEndFrame);
    AnimTrack* track = mAnim->mTracks;
    if (track->mFrame != frame) {
        track->mFrame = frame;
        track->mIsFrameSet = true;
    }

    mStateMachine.initialize(this, 11);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 11;
    mStateMachine.registerState(cState_WalkSt, "cState_WalkSt", &EnemyGapura::enterWalkSt, &EnemyGapura::executeWalkSt, NULL);
    mStateMachine.registerState(cState_WalkMd, "cState_WalkMd", &EnemyGapura::enterWalkMd, &EnemyGapura::executeWalkMd, NULL);
    mStateMachine.registerState(cState_WalkEd, "cState_WalkEd", &EnemyGapura::enterWalkEd, &EnemyGapura::executeWalkEd, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyGapura::enterWait, &EnemyGapura::executeWait, NULL);
    mStateMachine.registerState(cState_AttackPlayerSt, "cState_AttackPlayerSt", &EnemyGapura::enterAttackPlayerSt, &EnemyGapura::executeAttackPlayerSt, NULL);
    mStateMachine.registerState(cState_AttackPlayerMd, "cState_AttackPlayerMd", &EnemyGapura::enterAttackPlayerMd, &EnemyGapura::executeAttackPlayerMd, NULL);
    mStateMachine.registerState(cState_AttackPlayerEd, "cState_AttackPlayerEd", &EnemyGapura::enterAttackPlayerEd, &EnemyGapura::executeAttackPlayerEd, NULL);
    mStateMachine.registerState(cState_RotateSt, "cState_RotateSt", &EnemyGapura::enterRotateSt, &EnemyGapura::executeRotateSt, NULL);
    mStateMachine.registerState(cState_Rotate, "cState_Rotate", &EnemyGapura::enterRotate, &EnemyGapura::executeRotate, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyGapura::enterReaction, &EnemyGapura::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyGapura::enterDie, &EnemyGapura::executeDie, NULL);
    mStateMachine.change(cState_Wait);

    mBlockedDirections.initialize(mCollisionRadius, 0.12f);
    mDirectionSelector = new RandomSelector(4);
    mEaseOutAngle = new EaseOutAngle(1.0f / 24);
    setLaunchAnim(18, -1);
    mStunAnim = 15;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setKnockBackAnim(14, -1, 0x7FFF);
    setFallAnim(18);
    mAttackWaitTimer.mTime = 180;
    mAttackWaitTimer.mDuration = 180;
    mAttackWaitTimer.mRate = 1.0f / 180;
}

EnemyGapura::~EnemyGapura()
{

}

// The player has to be in front of it, within 2.8 units and at about the same height.
bool EnemyGapura::canAttackPlayer()
{
    s32 angleDiff;
    sead::Vector3f toPlayer;
    f32 x;
    s32 canAttack;
    toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mPosition);
    s32 playerAngle = angleOf(toPlayer);
    angleDiff = mAngle - playerAngle;
    if ((u32)absAngle(&angleDiff) <= 0x40000000) {
        f32 toPlayerX = toPlayer.x;
        f32 toPlayerZ = toPlayer.z;
        if (toPlayerX * toPlayerX + toPlayerZ * toPlayerZ < 7.8399997f) {
            f32 y = toPlayer.y;
            if (!(0.0f < y)) y = -y;
            if (y < 0.3f && mAttackWaitTimer.mTime >= mAttackWaitTimer.mDuration) {
                canAttack = 1;
                return canAttack;
            }
        }
    }
    canAttack = 0;
    return canAttack;
}
