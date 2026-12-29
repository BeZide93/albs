#include "Actor/Enemy/EnemyOctorok.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyOctorokDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/ObjOctorokRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/Vector.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersNpcGameStadium.hpp"
#include "Types.hpp"

bool EnemyOctorok::preCalc()
{
    return Actor::preCalc();
}

void EnemyOctorok::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{

}

EnemyReactionKind EnemyOctorok::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    mStatus |= 128;
    return reaction;
}

void EnemyOctorok::calc()
{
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

void EnemyOctorok::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyOctorok::onCollide(ContactInfo* contact)
{
    f32 x;
    if ((u8)mStateMachine.mState == cState_Walk && mForward.x * contact->mNormal.x + mForward.y * contact->mNormal.y + mForward.z * contact->mNormal.z < -0.6f) {
        mHasHitWall = true;
        mWallCount++;
        mStateMachine.change(cState_Turn);
    }
    return EnemyBase::onCollide(contact);
}

void EnemyOctorok::executeTurn()
{
    s32 targetAngle = mTargetAngle;
    if (mHasHitWall) {
        mAngle = targetAngle;
    } else if (!chase(&mAngle, targetAngle, sEnemyOctorokTurnSpeed)) {
        return;
    }
    mStateMachine.change(cState_Walk);
}

void EnemyOctorok::executeWait()
{
    if (getPlayerDistanceSq() < 400.0f) mStateMachine.change(cState_Turn);
}

void EnemyOctorok::executeWalk()
{
    f32 x;
    bool isVisible = isSphereInView(sWorldRenderer, &mPosition, 2.0f);
    StateMachine<EnemyOctorok>* stateMachine = &mStateMachine;
    if (!isVisible) {
        stateMachine->change(cState_Wait);
        return;
    }
    u32 duration = mReturnTimer.mDuration;
    u32 time = mReturnTimer.mTime;
    if (duration > time) mReturnTimer.mTime = (s32)time + 1;
    u32 time2 = mWalkTimer.mTime;
    if (mWalkTimer.mDuration <= time2) {
        stateMachine->change((u16)mArgs[1] != 0 ? 4 : 3);
        return;
    }
    mWalkTimer.mTime = (s32)time2 + 1;
    if (mReturnTimer.mTime >= duration) {
        f32 deltaX = mStartPosition.x - mPosition.x;
        f32 deltaZ = mStartPosition.z - mPosition.z;
        if (deltaX * deltaX + deltaZ * deltaZ > mRangeSq) {
            mReturnsHome = true;
            stateMachine->change(cState_Turn);
            mReturnTimer.mDuration = 0x78;
            stateMachine = NULL;
            mReturnTimer.mRate = 0.008333334f;
            mReturnTimer.mTime = (s32)stateMachine;
        }
    }
}

// Links the blocks of a buffer into a list of free ones: each begins with a pointer to the next.
static void* linkBlocks(void* buffer, s32 blockSize, s32 num)
{
    u8* block = (u8*)buffer;
    for (s32 i = 0; i < num - 1; i++) *(void**)(block + i * blockSize) = block + (i + 1) * blockSize;
    *(void**)(block + (num - 1) * blockSize) = NULL;
    return buffer;
}

EnemyOctorok::EnemyOctorok(ActorParam* param)
    : EnemyBase(param, &sEnemyOctorokParam),
      mFreeRocks(NULL),
      mRockWork(NULL),
      mRockNumMax(0),
      mTargetAngle(0),
      mWalkTimer(0xFFFF),
      mMouthJoint(0),
      mShotCount(0),
      mWallCount(0),
      mRangeSq(0.0f),
      mHasHitWall(false),
      mTurnsLeft(false),
      mReturnsHome(false)
{
    mRocks.mStartEnd.mPrev = &mRocks.mStartEnd;
    mRocks.mStartEnd.mNext = &mRocks.mStartEnd;
    mRocks.mCount = 0;
    mFreeRocks = linkBlocks(unk8D4, 0xC, 4);
    mRockWork = unk8D4;
    mRockNumMax = 4;

    mOwnCollisionDelegate = EnemyOctorokDelegate(this, &EnemyOctorok::onCollide);
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;

    createAnim(9);
    for (s32 i = 0; i < 9; i++) addAnim(i, sEnemyOctorokAnimNames[i]);
    startAnim();
    updateModel(NULL, false);

    mStateMachine.initialize(this, 10);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 10;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyOctorok::enterWait, &EnemyOctorok::executeWait, NULL);
    mStateMachine.registerState(cState_Turn, "cState_Turn", &EnemyOctorok::enterTurn, &EnemyOctorok::executeTurn, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyOctorok::enterWalk, &EnemyOctorok::executeWalk, NULL);
    mStateMachine.registerState(cState_AttackNormal, "cState_AttackNormal", &EnemyOctorok::enterAttackNormal, &EnemyOctorok::executeAttackNormal, NULL);
    mStateMachine.registerState(cState_AttackEight, "cState_AttackEight", &EnemyOctorok::enterAttackEight, &EnemyOctorok::executeAttackEight, NULL);
    mStateMachine.registerState(cState_CreateRock, "cState_CreateRock", &EnemyOctorok::enterCreateRock, &EnemyOctorok::executeCreateRock, NULL);
    mStateMachine.registerState(cState_AttackTurn, "cState_AttackTurn", &EnemyOctorok::enterAttackTurn, &EnemyOctorok::executeAttackTurn, NULL);
    mStateMachine.registerState(cState_Stiff, "cState_Stiff", &EnemyOctorok::enterStiff, &EnemyOctorok::executeStiff, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyOctorok::enterReaction, &EnemyOctorok::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyOctorok::enterDie, &EnemyOctorok::executeDie, NULL);
    mStateMachine.change(cState_Wait);

    mEnemyFlags |= 0x8000;
    mMouthJoint = mModel->findJoint("mouth");
    setKnockBackAnim(4, -1, 0x7FFF);
    setDieKnockBack(7, 8, -1, 0.3f, 0.04f, 21, false, 0x7FFF);
    setLaunchAnim(5, -1);
    setFallAnim(5);
    mStunAnim = 6;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    for (s32 i = 0; i < mRockNumMax; i++) requestRock();

    switch (mArgs[2]) {
    case 0:
        mRangeSq = 15.0f * 15.0f;
        break;
    case 1:
        mRangeSq = 10.0f * 10.0f;
        break;
    default:
        mRangeSq = 7.0f * 7.0f;
        break;
    }
}

EnemyOctorok::~EnemyOctorok()
{

}

void EnemyOctorok::requestRock()
{
    s32 param[178];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyOctorok) {
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjSlarokRock);
    } else {
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjOctorokRock);
    }
    ((ActorParam*)param)->mParentId = mId;
    ((ActorParam*)param)->mPosition = mPosition;
    ((ActorParam*)param)->mAngleY = mAngle;
    sActorMgr->requestSpawn(((ActorParam*)param));
}
