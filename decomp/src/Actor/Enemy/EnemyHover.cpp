#include "Actor/Enemy/EnemyHover.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays16.hpp"
#include "Types.hpp"

extern u8 data_00696F70[];
extern u8 data_00696F73[];
extern u8 data_00696F76[];
extern u8 data_00696F79[];
extern u8 data_00696F7C[];
extern u8 data_00696F7F[];
extern u8 data_00696F82[];
extern u8 data_00696F85[];

void EnemyHover::postCalc(s32 result)
{
    if (result == 0 && sEventMgr->mCurrent) {
        placeOnWater();
        updateModel(NULL, 0);
    }
    EnemyBase::postCalc(result);
}

void EnemyHover::enterDie()
{
    die(-1);
}

void EnemyHover::enterWait()
{
    f32 x;
    s32 newAngle;
    s32 directionAngle;
    s32 turns;
    playAnim(3, 0, 0);
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 heightDiff = playerPosition->y - mPosition.y;
    if (heightDiff < -0.1f || heightDiff > 0.1f || getPlayerDistanceSq() > 25.0f) {
        if (mHitWall) {
            u32 v4 = getRandom()->getU32(3);
            u8 direction = mDirection;
            s32 choice = (u8)v4;
            if ((u32)choice >= 3) choice = 0;
            if (direction == 0) {
                turns = (s32)data_00696F70;
            } else if (direction == 1) {
                turns = (s32)data_00696F73;
            } else if (direction == 2) {
                turns = (s32)data_00696F76;
            } else {
                turns = (s32)(direction == 3 ? (void*)data_00696F79 : direction == 4 ? (void*)data_00696F7C : direction == 5 ? (void*)data_00696F7F : direction == 6 ? (void*)data_00696F82 : (void*)data_00696F85);
            }
            u8 newDirection = field<u8>(turns, choice);
            switch (newDirection) {
            case 0:
                newAngle = 0x20000000;
                break;
            case 1:
                newAngle = 0x40000000;
                break;
            case 2:
                newAngle = 0x60000000;
                break;
            case 3:
                newAngle = (s32)(s32)0x80000000;
                break;
            case 4:
                newAngle = (s32)(s32)0xA0000000;
                break;
            case 5:
                newAngle = (s32)(s32)0xC0000000;
                break;
            case 6:
                newAngle = (s32)(s32)0xE0000000;
                break;
            default:
                newAngle = 0;
                break;
            }
            mTargetAngle = newAngle;
            mDirection = newDirection;
            goto L6D;
        }
        s32 v3 = (u8)getRandom()->getU32(8);
        mDirection = v3;
        directionAngle = getDirectionAngle(v3);
    } else {
        directionAngle = (u32)(degToAngle(22.5f) + getAngleToPlayer()) >> 0x1D << 0x1D;
    }
    mTargetAngle = directionAngle;
L6D:;
    mWaitFrames = ((s32)getRandom()->getU32(3) + 1) * 0xF << 1;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyHover::enterWalk()
{
    playAnim(1, 0, 0);
    mAngle = mTargetAngle;
    mSpeed = 0.1f + getRandom()->getF32() * 0.1f;
    mHitWall = false;
}

void EnemyHover::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Wait) return;
    mStateMachine.change(mLife <= 0 ? 3 : 0);
}

void EnemyHover::placeOnWater()
{
    s32 end[3];
    s32 correction[3];
    s32 query[11];
    sead::Vector3f start;
    s32 x;
    start = mPosition;
    s32 y = bits(mPosition.y);
    s32 z = bits(mPosition.z);
    field<s32>(end, 0x0) = bits(mPosition.x);
    field<s32>(end, 0x4) = y;
    field<s32>(end, 0x8) = z;
    start.y += 10.0f;
    field<f32>(end, 0x4) = flt(y) - 10.0f;
    x = bits(sead::Vector3f::zero.x);
    s32 y2 = bits(sead::Vector3f::zero.y);
    field<s32>(correction, 0x8) = bits(sead::Vector3f::zero.z);
    field<s32>(correction, 0x0) = x;
    field<s32>(correction, 0x4) = y2;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x20) = (s32)&start;
    field<s32>(query, 0x1C) = (s32)end;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 128;
    field<s32>(query, 0x0) = (s32)correction;
    if (sCollisionMgr->checkLine((SweepQuery*)query, 0xFF)) mPosition.y = field<f32>(end, 0x4) + field<f32>(correction, 0x4) + 0.01f;
}

// Directions are eighths of a turn, from 0 at 45 degrees.
s32 EnemyHover::getDirectionAngle(s32 direction)
{
    switch (direction) {
    case 0:
        return 0x20000000;
    case 1:
        return 0x40000000;
    case 2:
        return 0x60000000;
    case 3:
        return (s32)(s32)0x80000000;
    case 4:
        return (s32)(s32)0xA0000000;
    case 5:
        return (s32)(s32)0xC0000000;
    case 6:
        return (s32)(s32)0xE0000000;
    default:
        return 0;
    }
}

void EnemyHover::enterReaction()
{

}

void EnemyHover::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 2 && state != 3 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyHover::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyHover::executeWait()
{
    chaseRate(&mAngle, mTargetAngle, 0x2D82D82, 0x7FFFFFFF, 0.1f);
    if (isAnimEnd()) playAnim(0, -1, 0);
    if ((s32)mStateMachine.mTimer == mWaitFrames) mStateMachine.change(cState_Walk);
    applyGravity(&mVelocity.y, true, getGravity());
}

void EnemyHover::executeWalk()
{
    f32 x = mSpeed * 0.95f;
    mSpeed = x;
    setVelocity(mAngle, x);
    if (isAnimEnd()) playAnim(0, -1, 0);
    if ((s32)mStateMachine.mTimer == 0x3C) mStateMachine.change(cState_Wait);
    applyGravity(&mVelocity.y, true, getGravity());
    if (isOnWall()) mHitWall = true;
}

EnemyHover::EnemyHover(ActorParam* param)
    : EnemyBase(param, &sEnemyHoverParam)
{
    mStateMachine.mOwner = NULL;
    mTargetAngle = 0;
    mSpeed = 0.0f;
    mWaitFrames = 0;
    mDirection = 0;
    mHitWall = false;
    if (mFlagNums[0] != 0 && !isFlagOn(0)) {
        mIsDead = true;
    } else {
        createAnim(5);
        for (s32 i = 0; i < 5; i++) {
            addAnim(i, sEnemyHoverAnimNames[i]);
        }
        startAnim();
        placeOnWater();
        updateModel(NULL, 0);
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 4;
        mStateMachine.initialize(this, 4);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyHover::enterWait, &EnemyHover::executeWait, NULL);
        mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyHover::enterWalk, &EnemyHover::executeWalk, NULL);
        mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyHover::enterReaction, &EnemyHover::executeReaction, NULL);
        mStateMachine.registerState(cState_Die, "cState_Die", &EnemyHover::enterDie, &EnemyHover::executeDie, NULL);
        mStateMachine.change(cState_Wait);
        setMoveKind(3);
        setKnockBackAnim(2, -1, 0x7FFF);
        mStunAnim = 4;
        mStunSwing = 0xFF;
        mFloatsWhileStunned = false;
    }
}

EnemyHover::~EnemyHover()
{

}
