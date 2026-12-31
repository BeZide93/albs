#include "Actor/Enemy/EnemyLikeLikeStateBaseStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorStageWork.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyLikeLikeStateBase.hpp"
#include "Actor/Enemy/EnemyShooterStateBaseParts.hpp"
#include "Actor/Enemy/LikeLikeBaseState.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyKyameron.hpp"
#include "System/StateMachineEnemyRupeeLike.hpp"
#include "System/StateMachineEnemySoldier.hpp"
#include "Types.hpp"

void EnemyLikeLikeStateBase::executeGoHome()
{
    updateWalk(0.04f);
    if (mChaseWaitTimer != 0 || !isNearHome(Actor::getPlayerPosition(), mHomeRange) || !isNearHome(&mPosition, mHomeRange)) {
        u16 turnTimer = mTurnTimer;
        if (turnTimer == 0) {
            if (!isNearHome(&mPosition, mHomeRange * 0.3f)) {
                turnHome();
                return;
            }
            exitState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine, 0);
            ((StateMachineBase*)&mStateMachine)->setState(0);
            enterState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine);
            return;
        }
        mTurnTimer = turnTimer - 1;
    } else {
        exitState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine, 2);
        ((StateMachineBase*)&mStateMachine)->setState(2);
        enterState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine);
    }
}

void EnemyLikeLikeStateBase::exitEat(LikeLikeBaseState next)
{
    enableAttack();
    mIsHoldingPlayer = false;
    enablePush();
    if (mStateAfterEat != next && next != cLikeLikeBaseState_Spit) {
        PlayerMgr* playerMgr = sPlayerMgr;
        if (playerMgr) playerMgr->belchByLikeLike();
        ActorStageWork* stageWork = sActorMgr->mStageWork;
        s32 eatingLikeLikeId = stageWork->mEatingLikeLikeId;
        if (eatingLikeLikeId != 0 && eatingLikeLikeId == mId) stageWork->mEatingLikeLikeId = 0;
        mChaseWaitTimer = 0xFA;
    }
}

// The closer the enemy still is to where it began to eat, the longer it waits before it chases again.
void EnemyLikeLikeStateBase::exitRun(LikeLikeBaseState next)
{
    ActorStageWork* stageWork = sActorMgr->mStageWork;
    s32 eatingLikeLikeId = stageWork->mEatingLikeLikeId;
    if (eatingLikeLikeId != 0 && eatingLikeLikeId == mId) stageWork->mEatingLikeLikeId = 0;
    if (next != cLikeLikeBaseState_Walk) {
        setAnimFrame(0.0f);
        return;
    }
    f32 fromEatStartX = mPosition.x - mEatStartPosition.x;
    f32 fromEatStartZ = mPosition.z - mEatStartPosition.z;
    f32 closeness = 1.0f - __builtin_sqrtf(fromEatStartX * fromEatStartX + fromEatStartZ * fromEatStartZ) * 0.25f;
    if (closeness < 0.0f) {
        closeness = 0.0f;
    } else if (closeness > 1.0f) {
        closeness = 1.0f;
    }
    mChaseWaitTimer = toInt(closeness * 200.0f) + 0x3C;
}

void EnemyLikeLikeStateBase::enterDie()
{
    f32 x;
    ActorStageWork* stageWork = sActorMgr->mStageWork;
    s32 eatingLikeLikeId = stageWork->mEatingLikeLikeId;
    if (eatingLikeLikeId != 0 && eatingLikeLikeId == mId) stageWork->mEatingLikeLikeId = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    die(-1);
}

void EnemyLikeLikeStateBase::enterEat()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTimer = 0xC8;
    mStruggleNum = 0;
    mIsStruggling = false;
    mIsHoldingPlayer = true;
    disablePush();
}

void EnemyLikeLikeStateBase::enterRun()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(4, 1, 0);
    mWalkPhase = 0x40000000;
    mTurnTimer = 0x64;
}

// The enemy jumps onto the player and starts eating as soon as it is close enough.
void EnemyLikeLikeStateBase::executeEatStart()
{
    PlayerMgr* playerMgr = sPlayerMgr;
    if (playerMgr && playerMgr->canBeEaten()) {
        chaseRate(&mAngle, 0, 0x16C16C1, 0x38E38E3, 0.5f);
        chaseRate(&mPosition, *Actor::getPlayerPosition(), 0.5f, 0.1f, 1.0f);
        if (!isPlayerInRange(0.5f, 0.0f)) {
            u16 timer = mTimer;
            if (timer == 0) {
                mVelocity.y = getGroundVelocityY();
                goto L29;
            }
            mTimer = timer - 1;
        } else {
            exitState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine, 5);
            ((StateMachineBase*)&mStateMachine)->setState(5);
            enterState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine);
        }
        return;
    }
L29:;
    exitState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine, 0);
    ((StateMachineBase*)&mStateMachine)->setState(0);
    enterState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine);
}

void EnemyLikeLikeStateBase::enterSpit()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(3, -1, 0);
    mVelocity.y = 0.3f;
    PlayerMgr* playerMgr = sPlayerMgr;
    if (!playerMgr) return;
    playerMgr->belchByLikeLike();
}

void EnemyLikeLikeStateBase::enterWalk()
{
    f32 x;
    playAnim(0, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    u32 turn = sPadMgr->mRandom.getU32(0x671C71C7);
    if ((s32)(turn & 1) != 0) turn = -turn;
    mTargetAngle = turn;
    mTurnTimer = 0x64;
}

void EnemyLikeLikeStateBase::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == 0) {
        if (mLife > 0) {
            exitState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine, 0);
            ((StateMachineBase*)&mStateMachine)->setState(0);
            enterState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine);
            return;
        }
        exitState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine, 9);
        ((StateMachineBase*)&mStateMachine)->setState(9);
        enterState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine);
    }
}

void EnemyLikeLikeStateBase::enterGoHome()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    turnHome();
}

// Only one of all Like Likes may eat the player at a time; the others give up and go home.
void EnemyLikeLikeStateBase::executeChasePlayer()
{
    sead::Vector3f toPlayer;
    f32 x;
    ActorStageWork* stageWork = sActorMgr->mStageWork;
    if (stageWork->mEatingLikeLikeId != 0) {
        mChaseWaitTimer = 0x96;
    } else {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        toPlayer.setSub(*playerPosition, mPosition);
        mTargetAngle = getAngle(toPlayer.x, toPlayer.z);
        updateWalk(0.04f);
        if (isPlayerInRange(1.5f, 0.0f)) {
            PlayerMgr* playerMgr = sPlayerMgr;
            if (playerMgr && !playerMgr->isPlayerScaled()) {
                PlayerMgr* playerMgr2 = sPlayerMgr;
                if (playerMgr2 && playerMgr2->canBeEaten() && stageWork->mEatingLikeLikeId == 0) {
                    stageWork->mEatingLikeLikeId = mId;
                    exitState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine, 4);
                    ((StateMachineBase*)&mStateMachine)->setState(4);
                    enterState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine);
                    return;
                }
            }
        }
        f32 range = mHomeRange + 0.5f;
        if (isNearHome(&mPosition, range) && isNearHome(playerPosition, range)) return;
    }
    exitState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine, 1);
    ((StateMachineBase*)&mStateMachine)->setState(1);
    enterState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine);
}

void EnemyLikeLikeStateBase::executeAttackPlayer()
{
    s32 phase = mWalkPhase + 0xAAAAAAA;
    mWalkPhase = phase;
    f32* sinCos = &sSinCosTable[((u32)phase >> 0x18) * 4];
    moveByAngle(&mPosition, mTargetAngle, (*sinCos + sinCos[1] * ((f32)(u32)(phase & 0xFFFFFF) * 5.9604645e-8f)) * mAttackSpeed);
    f32 attackSpeed = mAttackSpeed;
    s32 walkPhase = mWalkPhase;
    if (!(attackSpeed >= 0.0f)) {
        if (walkPhase < (s32)(s32)0xD5555556) {
            mChaseWaitTimer = 0x64;
            mVelocity.y = getGroundVelocityY();
            exitState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine, 0);
            ((StateMachineBase*)&mStateMachine)->setState(0);
            enterState((StateMachine<EnemyLikeLikeStateBase>*)&mStateMachine);
        }
    } else if (walkPhase > 0x40000000) {
        mAttackSpeed = -attackSpeed;
    }
}

void EnemyLikeLikeStateBase::exitEatStart(LikeLikeBaseState next)
{
    if (next == cLikeLikeBaseState_Eat) return;
    enableAttack();
    mChaseWaitTimer = 0x96;
    ActorStageWork* stageWork = sActorMgr->mStageWork;
    s32 eatingLikeLikeId = stageWork->mEatingLikeLikeId;
    if (eatingLikeLikeId != 0 && eatingLikeLikeId == mId) stageWork->mEatingLikeLikeId = 0;
}

void EnemyLikeLikeStateBase::enterEatStart()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(1, -1, 0);
    mTimer = 0x3C;
    mVelocity.y = 0.8f;
    mEatStartPosition = mPosition;
    disableAttack();
}

void EnemyLikeLikeStateBase::enterReaction()
{
    ActorStageWork* stageWork = sActorMgr->mStageWork;
    s32 eatingLikeLikeId = stageWork->mEatingLikeLikeId;
    if (eatingLikeLikeId != 0 && eatingLikeLikeId == mId) stageWork->mEatingLikeLikeId = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyLikeLikeStateBase::enterChasePlayer()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTimer = 0;
}

void EnemyLikeLikeStateBase::enterAttackPlayer()
{
    sead::Vector3f toPlayer;
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mAttackSpeed = 0.3f;
    mWalkPhase = 0;
    mVelocity.y = 0.3f;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    mTargetAngle = getAngle(toPlayer.x, toPlayer.z);
}
