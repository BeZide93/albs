#include "Actor/Boss/EnemySandBossChildParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/EnemySandBoss.hpp"
#include "Actor/Boss/EnemySandBossChild.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays19.hpp"
#include "Types.hpp"

extern s32 data_00699114;
extern s32 data_00699118;
extern u8 data_0069911C[];

void EnemySandBossChild::executeLaunched()
{
    sead::Vector3f movement;
    f32 y;
    f32 z;
    f32 x = mPosition.x;
    if (mArea.mMin.x <= x && x <= mArea.mMax.x) {
        y = mPosition.y;
        if (mArea.mMin.y <= y && y <= mArea.mMax.y) {
            z = mPosition.z;
            if (mArea.mMin.z <= z && mArea.mMax.z >= z) goto L21;
        }
    }
    turnBack(&mVelocity);
L21:;
    u32 time = mStateTimer.mTime;
    f32 height = mJumpAcceleration * ((f32)(u32)time * (f32)(u32)time) + mJumpSpeed * (f32)(u32)time + mStartPosition.y;
    mPosition.y = height;
    if (time < mStateTimer.mDuration) mStateTimer.mTime = (s32)time + 1;
    f32 z2 = mPosition.z;
    movement.x = mPosition.x;
    movement.y = height;
    movement.z = z2;
    movement.setAdd(movement, mVelocity);
    movement.setSub(movement, mPrevPosition);
    f32 x15 = movement.x;
    f32 z3 = movement.z;
    mPitch = -getAngle(movement.y, __builtin_sqrtf(x15 * x15 + z3 * z3));
    if (isOnGround() || mPosition.y <= mGroundHeight) {
        mPosition.y = mGroundHeight;
        mStateMachine.change(cState_Move);
    }
}

void EnemySandBossChild::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Launched) {
        if (mLife > 0) {
            mStateMachine.change(cState_Move);
            playAnim(1, -1, 0);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

// Sends it to somewhere near the middle of its area.
void EnemySandBossChild::turnBack(sead::Vector3f* velocity)
{
    sead::Vector3f toPoint;
    f32 x = velocity->x;
    f32 y = velocity->y;
    f32 z = velocity->z;
    toPoint = mAreaCenter;
    sead::Random* random = getRandom();
    f32 x2 = toPoint.x;
    f32 minX = x2 - 10.0f;
    toPoint.x = random->getF32() * (x2 + 10.0f - minX) + minX;
    sead::Random* random2 = getRandom();
    f32 z2 = toPoint.z;
    f32 minZ = z2 - 10.0f;
    toPoint.z = random2->getF32() * (z2 + 10.0f - minZ) + minZ;
    toPoint.setSub(toPoint, mPosition);
    makeVector(velocity, getAngle(toPoint.x, toPoint.z), __builtin_sqrtf(x * x + y * y + z * z));
    velocity->y = 0.0f;
}

void EnemySandBossChild::enterLaunched()
{
    sead::Vector3f scaledOffset;
    sead::Vector3f offset;
    sead::Vector3f fromPlayer;
    sead::Vector3f velocity;
    f32 x;
    updateDirections();
    velocity.setMul(mForward, 0.14f);
    f32 x8 = velocity.x;
    f32 y = velocity.y;
    f32 z = velocity.z;
    offset.x = x8;
    offset.y = y;
    offset.z = z;
    mVelocity.x = x8;
    mVelocity.y = y;
    mVelocity.z = z;
    mJumpAcceleration = -(0.004444445f * 3.0f);
    mJumpSpeed = 0.40000004f;
    mEnemyFlags |= 0x800;
    mStateTimer.mDuration = 0x96;
    mStateTimer.mRate = 0.006666667f;
    mStateTimer.mTime = 0;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x9 = playerPosition->x;
    f32 y2 = playerPosition->y;
    mTargetPosition.z = playerPosition->z;
    mTargetPosition.x = x9;
    mTargetPosition.y = y2;
    fromPlayer.setSub(mPosition, *Actor::getPlayerPosition());
    scaledOffset.setMul(fromPlayer, getRandom()->getF32() * 0.7f + -0.2f);
    offset = scaledOffset;
    mTargetPosition.setAdd(mTargetPosition, offset);
    mTargetPosition.y = mPosition.y;
}

void EnemySandBossChild::enterReaction()
{

}

bool EnemySandBossChild::isInRange()
{
    bool isNear = EnemyBase::isInRange();
    if (!isNear) mIsDead = true;
    return isNear;
}

void EnemySandBossChild::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{

}

EnemyReactionKind EnemySandBossChild::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    return reaction;
}

void createEnemySandBossChild(sead::Vector3f* position, s32* angle, s32 parentId)
{
    s32 param[177];
    sead::Vector3f direction;
    sead::Matrix33f tilt;
    sead::Vector3f offset = {0.0f, 0.0f, 0.0f}; // the game never sets it: whatever the stack held
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemySandBossChild);
    ((ActorParam*)param)->mParentId = parentId;
    makeVector(&direction, *angle, 1.0f);
    direction.y = 0.0f;
    sWorldRenderer->makeTiltMatrix(&tilt, &direction, 1.0f, 0.5f);
    ((ActorParam*)param)->mPosition.setAdd(offset, *position);
    ((ActorParam*)param)->mAngleY = *angle;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

bool EnemySandBossChild::onCollide(ContactInfo* contact)
{
    sead::Vector3f wallNormal;
    sead::Vector3f reflection;
    sead::Vector3f doubleReflection;
    f32 x;
    if (!mHasBounced) {
        f32 y = contact->mNormal.y;
        if (!(y > 0.0f)) y = -y;
        if (y < 0.4f) {
            f32 y2 = contact->mNormal.y;
            f32 z = contact->mNormal.z;
            wallNormal.x = contact->mNormal.x;
            wallNormal.y = y2;
            wallNormal.z = z;
            wallNormal.y = 0.0f;
            doubleReflection.setMul(wallNormal, (mVelocity.x * wallNormal.x + mVelocity.y * 0.0f + mVelocity.z * z) * 2.0f);
            reflection = doubleReflection;
            mVelocity.setSub(mVelocity, reflection);
            mHasBounced = true;
            mBounceTimer.mDuration = 5;
            mBounceTimer.mRate = 0.2f;
            mBounceTimer.mTime = 0;
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemySandBossChild::startDie()
{
    mStateMachine.change(cState_Die);
}

void EnemySandBossChild::calc()
{
    if (mHasBounced) {
        u32 time = mBounceTimer.mTime;
        if (time < mBounceTimer.mDuration) {
            mBounceTimer.mTime = (s32)time + 1;
        } else {
            mHasBounced = false;
        }
    }
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 2 && state != 3 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemySandBossChild::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemySandBossChild::executeMove()
{
    sead::Vector3f steering;
    sead::Vector3f toTarget;
    f32 y;
    f32 z;
    f32 x = mPosition.x;
    if (mArea.mMin.x <= x && x <= mArea.mMax.x) {
        y = mPosition.y;
        if (mArea.mMin.y <= y && y <= mArea.mMax.y) {
            z = mPosition.z;
            if (mArea.mMin.z <= z && mArea.mMax.z >= z) goto L22;
        }
    }
    turnBack(&mVelocity);
L22:;
    if (getAnim() == 0 && isAnimEnd()) playAnim(1, -1, 0);
    f32 x12 = mVelocity.x;
    f32 z2 = mVelocity.z;
    s32 isTurning = chase(&mMovePitch, -getAngle(mVelocity.y, __builtin_sqrtf(x12 * x12 + z2 * z2)), sEnemySandBossChildTurnSpeed);
    if (isTurning == 0) mPitch = mMovePitch;
    if (isTurning != 0) mEnemyFlags &= ~0x800;
    if (!mHasReachedTarget) {
        toTarget.setSub(mTargetPosition, mPosition);
        s32 targetAngle = getAngle(toTarget.x, toTarget.z);
        s32 oldAngle = mAngle;
        s32 turn = toInt((f32)(targetAngle - oldAngle) * 0.1f);
        mAngleSpeed = turn;
        makeVector(&steering, oldAngle + turn, 0.1f);
        steering.y = 0.0f;
        mVelocity.setAdd(mVelocity, steering);
        f32 x25 = mVelocity.x;
        f32 z3 = mVelocity.z;
        f32 speed = __builtin_sqrtf(x25 * x25 + z3 * z3);
        if (speed > 0.0f && speed > 0.14f) mVelocity.setMul(mVelocity, 0.14f / speed);
    }
    s32 moveAngle = getAngle(mVelocity.x, mVelocity.z);
    chase(&mAngle, moveAngle, sEnemySandBossChildTurnSpeed);
    f32 x30 = mTargetPosition.x - mPosition.x;
    f32 x31 = mTargetPosition.z - mPosition.z;
    if (x30 * x30 + x31 * x31 < 2.0f) {
        mAngleSpeed = 0;
        mHasReachedTarget = true;
    }
    if ((s32)mStateMachine.mTimer > 0x1F4) mStateMachine.change(cState_Die);
}

EnemySandBossChild::EnemySandBossChild(ActorParam* param)
    : EnemyBase(param, &sEnemySandBossChildParam)
{
    f32 x;
    f32 y;
    f32 z;
    mStateMachine.mOwner = NULL;
    s32 v = data_00699114;
    s32 v2 = data_00699118;
    mOwnHitDelegate.mOwner = this;
    mOwnHitDelegate.mFunction[0] = v;
    mOwnHitDelegate.mFunction[1] = v2;
    copy<2>((void*)mCollideDelegate.mFunction, (void*)data_0069911C);
    mCollideDelegate.mOwner = this;
    mJumpAcceleration = 0.0f;
    mJumpSpeed = 0.0f;
    unk908 = 0.0f;
    unk90C = 0.0f;
    unk910 = 0.0f;
    mBounceTimer.mTime = 0;
    mBounceTimer.mDuration = 0;
    mBounceTimer.mRate = 1.0f;
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
    unk92C = 0.0f;
    mGroundHeight = 0.0f;
    mMovePitch = 0;
    mTargetPosition = *&sead::Vector3f::zero;
    mArea.mMin.x = 3.40282347e38f;
    mArea.mMin.y = 3.40282347e38f;
    mArea.mMin.z = 3.40282347e38f;
    mArea.mMax.x = -3.40282347e38f;
    mArea.mMax.y = -3.40282347e38f;
    mArea.mMax.z = -3.40282347e38f;
    x = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    mAreaCenter.z = sead::Vector3f::zero.z;
    mAreaCenter.x = x;
    mAreaCenter.y = y;
    mHasBounced = false;
    mHasReachedTarget = false;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    createAnim(4);
    for (s32 i = 0; i < 4; i++) {
        addAnim(i, sEnemySandBossChildAnimNames[i]);
    }
    startAnim();
    playAnim(0, -1, 0);
    setAnimSpeed(0.0f);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Launched, "cState_Launched", &EnemySandBossChild::enterLaunched, &EnemySandBossChild::executeLaunched, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemySandBossChild::enterMove, &EnemySandBossChild::executeMove, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemySandBossChild::enterReaction, &EnemySandBossChild::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemySandBossChild::enterDie, &EnemySandBossChild::executeDie, NULL);
    mStateMachine.change(cState_Launched);
    updateModel(NULL, 0);
    mEnemyFlags &= ~0x8000;
    mHitCallback = (EnemyBaseDelegate*)&mOwnHitDelegate;
    setMoveKind(1);
    mStunAnim = 3;
    mStunSwing = -1;
    mFloatsWhileStunned = true;
    setKnockBackAnim(2, -1, 1 * 0x7FFF);
    setDieKnockBack(2, -1, -1, -1.0f, -1.0f, -1, false, 1 * 0x7FFF);
    z = sead::Vector3f::zero.z;
    f32 x30 = sead::Vector3f::zero.y + 0.5f;
    mModelOffset.x = sead::Vector3f::zero.x;
    mModelOffset.y = x30;
    mModelOffset.z = z;
    Actor* actor = sActorMgr->mTable.findById(param->mParentId);
    if (!actor) {
        mIsDead = true;
    } else {
        EnemySandBoss* enemySandBoss = sead::DynamicCast<EnemySandBoss>(actor);
        mGroundHeight = enemySandBoss->mUpperHeight;
        mArea.mMin = enemySandBoss->mChildArea.mMin;
        mArea.mMax = enemySandBoss->mChildArea.mMax;
        Rail* fightRail = enemySandBoss->mFightRail;
        RailPoint** p = fightRail->mPoints.ptrs();
        RailPoint* centerPoint = p && (u32)fightRail->mPoints.mPtrNum > 4 ? p[4] : NULL;
        f32 x31 = centerPoint->mPosition.x;
        f32 y2 = centerPoint->mPosition.y;
        mAreaCenter.z = centerPoint->mPosition.z;
        mAreaCenter.x = x31;
        mAreaCenter.y = y2;
    }
}

EnemySandBossChild::~EnemySandBossChild()
{

}
