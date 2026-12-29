#include "Actor/Enemy/EnemyOmugai.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "System/Random.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "Types.hpp"

void EnemyOmugai::exitHooked(s32 next)
{
    mEnemyFlags = (mEnemyFlags | 128) & ~0x4000;
}

void EnemyOmugai::exitWalkSt(s32 next)
{
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyOmugai::enterHooked()
{
    f32 x;
    mAngle = getAngleToPlayer();
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags = mEnemyFlags & ~128 | 0x4000;
    playAnim(0xF, -1, 0);
}

void EnemyOmugai::enterWalkEd()
{
    playAnim(3, 0, 0);
}

void EnemyOmugai::enterWalkSt()
{

}

void EnemyOmugai::setHasShell(bool hasShell)
{
    f32 x;
    f32 y;
    if (mHasShell != hasShell) {
        mHasShell = hasShell;
        if (!hasShell) {
            changeHitAttr(mBareHitAttr);
            setKnockBackAnim(8, -1, 0x7FFF);
            setShapeAttribute(mBodyShape, 0, 0, 1);
            setShapeAttribute(mBody2Shape, 0, 0, 1);
            f32 x5 = mBodyOffset.x;
            y = mBodyOffset.y;
            mBodyOffset.x = x5;
            mBodyOffset.y = y;
            mBodyOffset.z = 0.0f;
            mAttackOffset.x = x5;
            mAttackOffset.y = y;
            mAttackOffset.z = 0.0f;
            return;
        }
        changeHitAttr(mShellHitAttr);
        setKnockBackAnim(5, 0, 0x7FFF);
        setShapeAttribute(mBodyShape, 5, 0, 1);
        setShapeAttribute(mBody2Shape, 5, 0, 1);
        f32 x10 = mBodyOffset.x;
        f32 y2 = mBodyOffset.y;
        mBodyOffset.x = x10;
        mBodyOffset.y = y2;
        mBodyOffset.z = -0.5f;
        mAttackOffset.x = x10;
        mAttackOffset.y = y2;
        mAttackOffset.z = -0.5f;
    }
}

void EnemyOmugai::exitFlyHide(s32 next)
{
    enablePush();
}

void EnemyOmugai::enterFlyHide()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
    disablePush();
}

void EnemyOmugai::enterFlyWait()
{
    f32 x;
    mModelScale.x = 0.95f;
    mModelScale.y = 0.95f;
    mModelScale.z = 0.95f;
    changeAnim(0, -1, 0);
    setHasShell(true);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    s32 frames = (s32)getRandom()->getU32(0x96) + 0x1E;
    mTimer.mDuration = frames;
    if (frames == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTimer.mTime = 0;
    setMoveKind(1);
    setExtraSphere(&sEnemyOmugaiShellOffset, 0, 0.6f);
}

void EnemyOmugai::enterFlyWalk()
{
    s32 targetAngle;
    if (mHitWall == 1) {
        mTargetAngle += (s32)(s32)0x80000000;
        u32 v = getRandom()->getU32(0x55555555);
        mTargetAngle = v + mTargetAngle + (s32)(s32)0xD5555556;
    } else {
        if (getPlayerDistanceSq() > 9.0f || getRandom()->getU32(0x64) >= 0x1E) {
            targetAngle = getRandom()->getU32();
        } else {
            targetAngle = getAngleToPlayer();
        }
        mTargetAngle = targetAngle;
    }
    setVelocity(mTargetAngle, 0.05f);
    s32 frames = (s32)getRandom()->getU32(0x28) + 0x14;
    mTimer.mDuration = frames;
    if (frames == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTimer.mTime = 0;
    mHitWall = false;
}
