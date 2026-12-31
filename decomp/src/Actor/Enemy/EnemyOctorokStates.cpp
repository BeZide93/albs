#include "Actor/Enemy/EnemyOctorokStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyOctorok.hpp"
#include "Actor/Object/ObjOctorokRock.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

void EnemyOctorok::enterDie()
{
    die(-1);
}

void EnemyOctorok::enterTurn()
{
    sead::Vector3f toStart;
    s32 homeAngle;
    s32 newAngle;
    f32 z;
    s32 isTooFar = 0;
    if ((u8)mStateMachine.mPrevState != cState_Walk) {
        f32 deltaX = mStartPosition.x - mPosition.x;
        f32 deltaZ = mStartPosition.z - mPosition.z;
        if (deltaX * deltaX + deltaZ * deltaZ > mRangeSq) isTooFar = 1;
    }
    changeAnim(0, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mAngleSpeed = 0;
    bool v4 = mHasHitWall;
    if (!v4) {
        if ((mReturnsHome | isTooFar) != 0) {
            toStart = mStartPosition;
            toStart.setSub(toStart, mPosition);
            z = toStart.z;
            f32 x11 = toStart.x;
            if (z == 0.0f && x11 == 0.0f) {
                homeAngle = 0;
            } else if (!(z >= 0.0f)) {
                if (!(x11 >= 0.0f)) {
                    if (!(z <= x11)) {
                        homeAngle = (s32)(s32)0xC0000000 - atanTable(z / x11);
                    } else {
                        homeAngle = atanTable(x11 / z) + (s32)(s32)0x80000000;
                    }
                } else if (!(-z >= x11)) {
                    homeAngle = atanTable(-z / x11) + 0x40000000;
                } else {
                    homeAngle = (s32)(s32)0x80000000 - atanTable(x11 / -z);
                }
            } else if (!(x11 >= 0.0f)) {
                if (!(z >= -x11)) {
                    homeAngle = atanTable(z / -x11) + (s32)(s32)0xC0000000;
                } else {
                    homeAngle = -atanTable(-x11 / z);
                }
            } else if (!(z >= x11)) {
                homeAngle = 0x40000000 - atanTable(z / x11);
            } else {
                homeAngle = atanTable(x11 / z);
            }
            mTargetAngle = (u32)(homeAngle + 0x20000000) >> 0x1E << 0x1E;
            return;
        }
        newAngle = getRandom()->getU32(4) << 0x1E;
    } else {
        if (mWallCount > 2) {
            u32 v15 = getRandom()->getU32();
            s32 targetAngle = mTargetAngle;
            mTargetAngle = (s32)(v15 & 1) != 0 ? targetAngle + 0x40000000 : targetAngle + (s32)(s32)0xC0000000;
            mWallCount = 0;
            return;
        }
        newAngle = mTargetAngle + (s32)(s32)0x80000000;
    }
    mTargetAngle = newAngle;
}

void EnemyOctorok::enterWait()
{
    f32 x;
    playAnim(1, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyOctorok::enterWalk()
{
    changeAnim(0, -1, 0);
    updateDirections();
    mVelocity.setMul(mForward, 0.1f);
    if (mHasHitWall || mReturnsHome) {
        mHasHitWall = false;
        mReturnsHome = false;
        return;
    }
    s32 frames = (s32)getRandom()->getU32(0x28) + 0x32;
    mWalkTimer.mDuration = frames;
    if (frames == 0) {
        mWalkTimer.mRate = 0.0f;
    } else {
        mWalkTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mWalkTimer.mTime = 0;
    mReturnTimer.mDuration = 0;
    mReturnTimer.mRate = 0.0f;
    mReturnTimer.mTime = 0;
}

void EnemyOctorok::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Wait) {
        if (mLife > 0) {
            mShotCount = 0;
            mStateMachine.change(cState_Wait);
            mReturnTimer.mDuration = 0;
            mReturnTimer.mRate = 0.0f;
            mReturnTimer.mTime = 0;
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyOctorok::enterStiff()
{
    playAnim(1, -1, 0);
}

void EnemyOctorok::executeAttackTurn()
{
    bool v = chase(&mAngle, mTargetAngle, sEnemyOctorokAttackTurnSpeed);
    if (v) {
        s32 targetAngle = mTargetAngle;
        mTargetAngle = mTurnsLeft ? targetAngle + 0x40000000 : targetAngle + (s32)(s32)0xC0000000;
        mStateMachine.change(cState_CreateRock);
    }
}

void EnemyOctorok::executeCreateRock()
{
    sead::Vector3f position;
    f32 x;
    s32 newState;
    if (isAnimFrame(8.0f)) {
        s32 mouthJoint = mMouthJoint;
        sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[mouthJoint];
        position.x = matrix34f->m[0][3];
        position.y = matrix34f->m[1][3];
        position.z = matrix34f->m[2][3];
        position.setMulAdd(0.2f, mForward, position);
        if (touchesWater()) position.y += 0.3f;
        s32 rock = (s32)((u8*)mRocks.mStartEnd.mNext + -0x4);
        s32 angle = mAngle;
        s32 id = mId;
        while ((u32)rock != (u32)(s32)&mIsInDungeonHera) {
            Actor* actor = sActorMgr->mTable.findById(field<s32>(rock, 0x0));
            if (actor && ((ObjOctorokRock*)actor)->shoot(&position, angle, id)) break;
            rock = field<s32>(rock, 0x8) - 4;
        }
        mShotCount++;
    }
    if (isAnimEnd()) {
        if ((u32)mShotCount > 7) {
            mShotCount = 0;
            newState = 7;
        } else {
            newState = 6;
        }
        mStateMachine.change(newState);
    }
}

void EnemyOctorok::executeAttackEight()
{
    if ((s32)mStateMachine.mTimer > 0x23) {
        if (getAnim() == 1) {
            playAnim(2, -1, 0);
            return;
        }
        if (getAnim() == 2 && isAnimEnd()) {
            playAnim(3, 2, 0);
            setAnimEndFrame(28.0f);
            mStateMachine.change(cState_CreateRock);
        }
    }
}

void EnemyOctorok::executeAttackNormal()
{
    sead::Vector3f position;
    f32 x;
    if ((s32)mStateMachine.mTimer > 0x23) {
        if (getAnim() == 1) {
            changeAnim(2, -1, 0);
            return;
        }
        if (getAnim() == 2) {
            if (isAnimEnd()) changeAnim(3, -1, 0);
        } else {
            if (isAnimFrame(8.0f)) {
                s32 mouthJoint = mMouthJoint;
                sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[mouthJoint];
                position.x = matrix34f->m[0][3];
                position.y = matrix34f->m[1][3];
                position.z = matrix34f->m[2][3];
                position.setMulAdd(0.2f, mForward, position);
                if (touchesWater()) position.y += 0.3f;
                s32 rock = (s32)((u8*)mRocks.mStartEnd.mNext + -0x4);
                s32 angle = mAngle;
                s32 id = mId;
                while ((u32)rock != (u32)(s32)&mIsInDungeonHera) {
                    Actor* actor = sActorMgr->mTable.findById(field<s32>(rock, 0x0));
                    if (actor && ((ObjOctorokRock*)actor)->shoot(&position, angle, id)) break;
                    rock = field<s32>(rock, 0x8) - 4;
                }
            }
            if (isAnimEnd()) mStateMachine.change(cState_Stiff);
        }
    }
}

void EnemyOctorok::enterReaction()
{

}

void EnemyOctorok::enterAttackTurn()
{
    playAnim(3, 2, 0);
    setAnimEndFrame(28.0f);
}

void EnemyOctorok::enterAttackEight()
{
    f32 x;
    playAnim(1, -1, 0);
    mStateMachine.mTimer = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    u32 v3 = getRandom()->getU32();
    if ((s32)(v3 & 1) != 0) {
        mTurnsLeft = true;
    } else {
        mTurnsLeft = false;
    }
    s32 targetAngle = mTargetAngle;
    mTargetAngle = mTurnsLeft ? targetAngle + 0x40000000 : targetAngle + (s32)(s32)0xC0000000;
}

void EnemyOctorok::enterAttackNormal()
{
    f32 x;
    mStateMachine.mTimer = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(1, -1, 0);
    updateDirections();
}
